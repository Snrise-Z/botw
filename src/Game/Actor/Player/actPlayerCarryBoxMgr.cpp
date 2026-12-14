#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"

#include <prim/seadScopedLock.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actMotorcycleMgr.h"
#include "Game/Actor/actActorInstParams.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/System/UIGlue.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking {

/// Debug flag stored in the game's .data section; it selects between deriving the put direction
/// from the screen centre ray and from the player's forward vector.
bool sUseScreenRayForPutDir = true;

/// Debug flag stored in the game's .data section; whether attaching a carry box to the player
/// should send the grab messages.
bool sSendCarryBoxMessages = true;

namespace {

bool isEffectActive(eft::Effect& effect) {
    auto* event = static_cast<xlink2::EventELink*>(effect.mELink.getEvent());
    return event != nullptr && event->getCreateId() == u32(effect.mELink.getCreateId()) &&
           !event->getBitFlag().isOnBit(4);
}

}  // namespace

SEAD_SINGLETON_DISPOSER_IMPL(PlayerCarryBoxMgr)

// NON_MATCHING: pure codegen difference. The demo matrices are copied from the
// sead::Matrix34f::ident global with memcpy instead of the original's register stores, and the
// item put offset stores are scheduled in a different order; every stored value is identical.
PlayerCarryBoxMgr::PlayerCarryBoxMgr() : mTransceiver(*this) {
    for (auto& mtx : mItemMtxs)
        mtx = sead::Matrix34f::ident;

    mItemPutOffsets[0][0].set(0.0f, 0.056f, 0.29f);
    mItemPutOffsets[1][0].set(-0.1f, 0.05f, 0.32f);
    mItemPutOffsets[1][1].set(0.1f, 0.05f, 0.34f);
    mItemPutOffsets[2][0].set(-0.1f, 0.03f, 0.37f);
    mItemPutOffsets[2][1].set(0.1f, 0.03f, 0.37f);
    mItemPutOffsets[2][2].set(0.0f, 0.1f, 0.3f);
    mItemPutOffsets[3][0].set(-0.1f, 0.02f, 0.37f);
    mItemPutOffsets[3][1].set(0.1f, 0.02f, 0.37f);
    mItemPutOffsets[3][2].set(-0.08f, 0.1f, 0.3f);
    mItemPutOffsets[3][3].set(0.07f, 0.1f, 0.35f);
    mItemPutOffsets[4][0].set(-0.1f, 0.0f, 0.36f);
    mItemPutOffsets[4][1].set(0.1f, -0.02f, 0.34f);
    mItemPutOffsets[4][2].set(-0.08f, 0.1f, 0.23f);
    mItemPutOffsets[4][3].set(0.0f, 0.14f, 0.35f);
    mItemPutOffsets[4][4].set(0.08f, 0.048f, 0.29f);

    // The entries that no supported number of items uses are cleared as well.
    mItemPutOffsets[0][1].set(0, 0, 0);
    mItemPutOffsets[0][2].set(0, 0, 0);
    mItemPutOffsets[0][3].set(0, 0, 0);
    mItemPutOffsets[0][4].set(0, 0, 0);
    mItemPutOffsets[1][2].set(0, 0, 0);
    mItemPutOffsets[1][3].set(0, 0, 0);
    mItemPutOffsets[1][4].set(0, 0, 0);
    mItemPutOffsets[2][3].set(0, 0, 0);
    mItemPutOffsets[2][4].set(0, 0, 0);
    mItemPutOffsets[3][4].set(0, 0, 0);

    auto* random = sead::GlobalRandom::instance();
#pragma clang loop unroll(disable)
    for (auto& dir : mItemPutRotate) {
        dir.set(random->getF32() * 2.0f - 1.0f, random->getF32() * 2.0f - 1.0f,
                random->getF32() * 2.0f - 1.0f);
    }
}

// NON_MATCHING: pure codegen difference. Our build emits one fewer vtable store because the
// second (empty) polymorphic base of the class is not modelled; the member destruction is
// identical.
PlayerCarryBoxMgr::~PlayerCarryBoxMgr() = default;

void PlayerCarryBoxMgr::init(sead::Heap* heap) {
    mSlots.init(heap, true);
}

bool PlayerCarryBoxMgr::isInactive() const {
    return mFlags.isOn(Flag::IsInactive);
}

void PlayerCarryBoxMgr::requestCreatePutItemActor(const char* name, sead::Heap* heap) {
    const auto lock = sead::makeScopedLock(mCriticalSection);
    if (!isInactive())
        mSlots.requestCreatePlayerPutItemActor(name, heap);
}

void PlayerCarryBoxMgr::setCarriedItemSlots(ksys::act::BaseProc* proc, CarriedItemSlots* slots) {
    const auto lock = sead::makeScopedLock(mCriticalSection);
    mCarriedItemSlots = slots;
}

s32 PlayerCarryBoxMgr::getNumCarryBoxItems() const {
    const auto lock = sead::makeScopedLock(mCriticalSection);
    if (mPlayerLink.hasProc() && mCarriedItemSlots)
        return mCarriedItemSlots->getNumItems();
    return 0;
}

bool PlayerCarryBoxMgr::getCarryBoxMtx(sead::Matrix34f* out) {
    if (!mPlayerLink.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mPlayerLink, &accessor);
    *out = accessor.getActorMtx();
    return true;
}

// NON_MATCHING: pure codegen difference. A few temporaries are placed in different stack slots,
// so the frame layout and the store scheduling around the calls differ; the calls and the logic
// are identical.
ksys::act::Actor* PlayerCarryBoxMgr::createPlayerPutCarryBox() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    mFlags.reset(Flag::IsReturningItems);

    uking::act::ActorInstParams params;
    params->add(true, "IsPlayerPut");

    ksys::res::ResourceMgrTask::instance()->updateSyncLoadCount(false);
    auto* actor = ksys::act::ActorCreator::instance()->createActor(
        "CarryBox", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params, false, false);
    ksys::res::ResourceMgrTask::instance()->updateSyncLoadCount(true);

    if (!actor)
        return nullptr;

    sead::Matrix34f mtx = sead::Matrix34f::ident;
    uking::calcPlayerPutCarryBoxMtx(&mtx, mtx, actor);
    actor->setMatrix(mtx, nullptr);

    if (auto* body = actor->getMainBody())
        body->setGravityFactor(0.0f);

    if (sUseScreenRayForPutDir) {
        sead::Vector2f screen_pos;
        uking::act::scaleByViewportHalfSize(&screen_pos, sead::Vector2f::zero);
        sead::Vector3f dir;
        if (!uking::act::calcScreenPosToWorldRayDir(screen_pos, &dir))
            return actor;
        mPutDir = dir;
    } else {
        ksys::act::ActorLinkConstDataAccess player;
        uking::act::PlayerInfo::getPlayerMaybe(&player);
        const sead::Matrix34f& player_mtx = player.getActorMtx();
        mPutDir.set(player_mtx.m[0][2], player_mtx.m[1][2], player_mtx.m[2][2]);
    }

    mPutDir.y = 0.0f;
    mPutDir.normalize();
    return actor;
}

// NON_MATCHING: only instruction selection and scheduling differ; the logic is identical.
void PlayerCarryBoxMgr::attachCarryBoxToPlayer(ksys::act::Actor* actor) {
    if (!mPlayerLink.hasProcById(actor))
        return;

    ksys::act::ActorLinkConstDataAccess player;
    uking::act::PlayerInfo::getPlayerMaybe(&player);

    ksys::act::ActorLinkConstDataAccess child;
    player.acquireConnectedCalcChild(&child);

    if (!child.hasProc(actor) && sSendCarryBoxMessages && player.hasProc()) {
        const auto* player_id = player.getMessageTransceiverId();
        mTransceiver.sendMessage(*player_id, ksys::MessageType(0x08000016), actor, true);
        mTransceiver.sendMessage(*actor->getMessageTransceiver().getId(),
                                 ksys::MessageType(0x1800004), nullptr, true);
    }
}

CarryBoxItemSlot* PlayerCarryBoxMgr::putActorInCarryBox(ksys::act::Actor* actor) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    auto* slot = mSlots.attachActorToSlot(actor);
    if (slot)
        return slot;

    if (!mPlayerLink.hasProc() || !mCarriedItemSlots) {
        mFlags.reset(Flag::IsPutMarkerEnabled);
        if (auto* box = createPlayerPutCarryBox()) {
            mPlayerLink.acquire(box, false);
            attachCarryBoxToPlayer(box);
        }
        if (mPlayerLink.hasProc() && mCarriedItemSlots)
            slot = mCarriedItemSlots->attachActorToSlot(actor);
    } else {
        slot = mCarriedItemSlots->attachActorToSlot(actor);
    }

    if (!slot)
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    return slot;
}

void PlayerCarryBoxMgr::requestPlayerPutItem(const char* name, sead::Heap* heap) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (isInactive())
        return;

    mFlags.set(Flag::IsCreatingItemActor);
    if (!mPlayerLink.hasProc()) {
        mFlags.reset(Flag::IsPutMarkerEnabled);
        mFlags.reset(Flag::IsReturningItemsToBox);
        if (auto* box = createPlayerPutCarryBox()) {
            mPlayerLink.acquire(box, false);
            attachCarryBoxToPlayer(box);
        }
    }

    if (mPlayerLink.hasProc() && mCarriedItemSlots)
        mCarriedItemSlots->requestCreatePlayerPutItemActor(name, heap);
}

// NON_MATCHING: only instruction selection and scheduling differ; the logic is identical.
void PlayerCarryBoxMgr::updateCarryBoxContainer() {
    const bool paused =
        ksys::act::BaseProcMgr::instance()->getMode() == ksys::act::BaseProcMgr::Mode::Paused;

    mSlots.updatePendingItemActors();
    if (paused)
        mSlots.wakeItemActors();
    else
        mSlots.sleepItemActors();

    for (auto it = mInactiveSlots.begin(); it != mInactiveSlots.end(); ++it) {
        if ((*it)->deleteBoxActorIfAllSlotsFree())
            return;
    }

    if (mPlayerLink.hasProc() && mCarriedItemSlots) {
        mFlags.change(Flag::IsCreatingItemActor, mCarriedItemSlots->updatePendingItemActors());

        if (mFlags.isOff(Flag::IsCreatingItemActor)) {
            s32 num_items;
            {
                const auto lock = sead::makeScopedLock(mCriticalSection);
                if (mPlayerLink.hasProc() && mCarriedItemSlots)
                    num_items = mCarriedItemSlots->getNumItems();
                else
                    num_items = 0;
            }

            if (num_items > 0)
                return;

            if (!ksys::ui::isPauseMenuOpen()) {
                mInactiveSlots.pushFront(mCarriedItemSlots);
                mPlayerLink.reset();
                mCarriedItemSlots = nullptr;
            }
        }
    } else {
        mFlags.reset(Flag::IsCreatingItemActor);
    }
}

// NON_MATCHING: only instruction selection and scheduling differ; the logic is identical.
void PlayerCarryBoxMgr::updatePutMarkerEffects() {
    if (!mPlayerLink.hasProc() || !mCarriedItemSlots) {
        if (mFlags.isOff(Flag::IsPutMarkerEffectVisible))
            return;
        mPutMarkerOkEffect.fadeXLink();
        mPutMarkerNgEffect.fadeXLink();
        mPutMarkerAirEffect.fadeXLink();
        mFlags.reset(Flag::IsPutMarkerEffectVisible);
        return;
    }

    if (mFlags.isOff(Flag::IsPutMarkerEffectVisible))
        mFlags.set(Flag::IsPutMarkerEffectVisible);

    bool can_put =
        !ksys::act::Attention::instance()->isCurrentAttActionCode(ksys::act::AttActionCode::Cook) &&
        !ksys::evt::Manager::instance()->hasActiveEvent() &&
        !ksys::act::Attention::instance()->isCurrentAttActionCode(ksys::act::AttActionCode::Put);
    if (auto* motorcycle_mgr = MotorcycleMgr::instance())
        can_put = can_put && motorcycle_mgr->getPendingEnergy() <= 0.0f;

    const s32 mode = can_put ? calcPutMarkerMtx() : 0;
    mCarriedItemSlots->setLaunchTargetPos(mLaunchTargetPos);

    switch (mode) {
    case 0:
        mPutMarkerOkEffect.fadeXLink();
        mPutMarkerNgEffect.fadeXLink();
        mPutMarkerAirEffect.fadeXLink();
        return;
    case 1:
        if (isEffectActive(mPutMarkerOkEffect))
            return;
        ksys::eft::System::instance()->searchAndEmitELink("PutMarker_OK",
                                                          &mPutMarkerOkEffect.mELink);
        mPutMarkerNgEffect.fadeXLink();
        mPutMarkerAirEffect.fadeXLink();
        return;
    case 2:
        if (isEffectActive(mPutMarkerNgEffect))
            return;
        ksys::eft::System::instance()->searchAndEmitELink("PutMarker_NG",
                                                          &mPutMarkerNgEffect.mELink);
        mPutMarkerOkEffect.fadeXLink();
        mPutMarkerAirEffect.fadeXLink();
        return;
    case 3:
        if (isEffectActive(mPutMarkerAirEffect))
            return;
        ksys::eft::System::instance()->searchAndEmitELink("PutMarker_Air",
                                                          &mPutMarkerAirEffect.mELink);
        mPutMarkerOkEffect.fadeXLink();
        mPutMarkerNgEffect.fadeXLink();
        return;
    default:
        return;
    }
}

}  // namespace uking
