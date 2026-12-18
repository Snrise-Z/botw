#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"

#include "Game/Actor/Player/actCarryBoxLaunchParams.h"

#include <prim/seadScopedLock.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actMotorcycleMgr.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLiftable.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/UIGlue.h"
#include "KingSystem/System/VFR.h"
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

[[gnu::visibility("hidden")]] CarryBoxLaunchParams sLaunchParams = {
    {2.0f, 0.1f, 7.0f, 1.0f, 1.3f, 7.0f, 0.2f, 0.73f, 1.25f},
    1.4f,
    2.8f,
    0.3f,
    0.5f,
    0.2f,
    0.6f,
    1.0f,
    0.0f,
    0.15f,
    0.3f,
};

// Launch height limits loaded from game data at runtime; they stay zero until then.
[[gnu::visibility("hidden")]] f32 sItemLaunchHeightRange[2] = {0.0f, 0.0f};

// Identity matrix that the demo matrices are reset to.
static const sead::Matrix34f sIdentityMtx(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                                          0.0f, 1.0f, 0.0f);

// Offset from the player's position to where a freshly created carry box is placed.
[[gnu::visibility("hidden")]] sead::Vector3f sPutPosOffset(0.0f, 1.17f, 0.35f);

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
    uking::calcPlayerPutCarryBoxMtx(mtx, &mtx, actor);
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
                mInactiveSlots.pushBack(mCarriedItemSlots);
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

void PlayerCarryBoxMgr::requestReturnHeldItems() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (mFlags.isOn(Flag::IsReturningItems))
        return;

    mFlags.set(Flag::IsReturningItems);

    if (mPlayerLink.hasProc() && mCarriedItemSlots)
        mCarriedItemSlots->removeItemBodiesFromWorld();

    if (auto* pause_menu = ui::PauseMenuDataMgr::instance()) {
        if (!pause_menu->isNothingBeingGrabbed())
            pause_menu->unholdGrabbedItems();
    }

    mSlots.clearItems(true);
}

bool PlayerCarryBoxMgr::removeCarriedItem(ksys::act::BaseProcLink* link) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (mFlags.isOn(Flag::IsInactive))
        return false;

    if (!mPlayerLink.hasProc() || !mCarriedItemSlots)
        return false;

    if (!mCarriedItemSlots->removeItemByLink(link, true))
        return false;

    if (auto* pause_menu = ui::PauseMenuDataMgr::instance())
        pause_menu->removeGrabbedItem(link);

    mSlots.removeItemByLink(link, false);
    return true;
}

bool PlayerCarryBoxMgr::removeItemByLink(ksys::act::BaseProcLink* link, bool delete_immediately) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (mFlags.isOn(Flag::IsInactive))
        return false;

    return mSlots.removeItemByLink(link, delete_immediately);
}

f32 PlayerCarryBoxMgr::getItemDemoProgress(ksys::act::BaseProc* actor) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (mPlayerLink.hasProc() && mCarriedItemSlots)
        return mCarriedItemSlots->getItemDemoProgress(actor, mDemoProgress);

    return 0.0f;
}

ksys::act::BaseProcLink* PlayerCarryBoxMgr::getBoxItemActorLink(s32 index) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (mPlayerLink.hasProc() && mCarriedItemSlots)
        return mCarriedItemSlots->getItemActorLink(index);

    return nullptr;
}

ksys::act::BaseProcLink* PlayerCarryBoxMgr::getItemActorLink(s32 index) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    return mSlots.getItemActorLink(index);
}

s32 PlayerCarryBoxMgr::getNumItems() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    return mSlots.getNumItems();
}

s32 PlayerCarryBoxMgr::getNumFairyMaterials() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (mPlayerLink.hasProc() && mCarriedItemSlots)
        return mCarriedItemSlots->getNumFairyItems();

    return 0;
}

s32 PlayerCarryBoxMgr::consumeCarriedBoxContents(ksys::act::Actor* actor,
                                                 sead::Buffer<sead::FixedSafeString<64>>* names) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    s32 num_items = 0;
    if (mPlayerLink.hasProc() && mCarriedItemSlots)
        num_items = mCarriedItemSlots->getItemActorNames(actor, names);

    mFlags.set(Flag::IsInactive);
    mFlags.reset(Flag::IsDemoActive);

    mDemoAngle = 0;
    mDemoBaseMtx = sIdentityMtx;
    mDemoLocAnimRootMtx = sIdentityMtx;
    mDemoFairyAnimRootMtx = sIdentityMtx;
    mDemoProgress = 0;

    return num_items;
}

void PlayerCarryBoxMgr::setDemoBaseMtx(const sead::Matrix34f& mtx) {
    mDemoBaseMtx = mtx;

    if (isDemoActive())
        ksys::Timer::update(&mDemoProgress, 1.0f);
}

void PlayerCarryBoxMgr::setDemoLocAnimRootMtx(const sead::Matrix34f& mtx) {
    mDemoLocAnimRootMtx = mtx;
}

void PlayerCarryBoxMgr::setDemoFairyAnimRootMtx(const sead::Matrix34f& mtx) {
    mDemoFairyAnimRootMtx = mtx;
}

// NON_MATCHING: pure codegen difference. The inlined matrix and quaternion products are
// vectorised with different registers and instruction scheduling, so the frame layout and the
// vector register usage differ; the calls, operands and results are identical.
void PlayerCarryBoxMgr::setDemoItemMtx(s32 index, const sead::Matrix34f& mtx) {
    const auto lock = sead::makeScopedLock(mCriticalSection);
    mItemMtxs[index] = mtx;

    const s32 num_items = getNumCarryBoxItems();
    if (num_items <= index)
        return;

    const u32 mask = 1u << index;
    if (mDemoItemFlags & mask)
        return;

    if (!mPlayerLink.hasProc() || !mCarriedItemSlots)
        return;

    auto* slot = mCarriedItemSlots->getUsedSlot(index);
    if (!slot)
        return;

    const sead::Matrix34f& anim_root =
        slot->isFairy() ? mDemoFairyAnimRootMtx : mDemoLocAnimRootMtx;

    sead::Matrix34f demo_mtx;
    demo_mtx.setMul(anim_root, mItemMtxs[index]);
    demo_mtx.setMul(mDemoBaseMtx, demo_mtx);

    sead::Quatf quat;
    demo_mtx.toQuat(quat);

    sead::Vector3f body_pos;
    sead::Quatf body_rot;
    slot->getBodyPosAndRot(&body_pos, &body_rot);

    slot->setDemoIndex(index);
    slot->getDemoOffset() = demo_mtx.getTranslation() - body_pos;

    quat.inverse();
    slot->getDemoQuat().setMul(quat, body_rot);

    mDemoItemFlags |= mask;
}

bool PlayerCarryBoxMgr::isDemoActive() const {
    return mFlags.isOn(Flag::IsDemoActive);
}

void PlayerCarryBoxMgr::startCarryBoxDemo() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    mDemoProgress = 0;
    mFlags.set(Flag::IsDemoActive);

    if (mPlayerLink.hasProc() && mCarriedItemSlots)
        mCarriedItemSlots->startItemsDemo();
}

void PlayerCarryBoxMgr::finishCarryBoxDemo() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    mDemoItemFlags = 0;
    mFlags.reset(Flag::IsInactive);
    mFlags.reset(Flag::IsDemoActive);
    mDemoProgress = 0;

    handleCarryBoxEventMaybe(4, mCarriedItemSlots);

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mPlayerLink, &accessor))
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
}

bool PlayerCarryBoxMgr::hasActiveCarryBox() const {
    return mPlayerLink.hasProc() && mFlags.isOff(Flag::IsInactive);
}

f32 PlayerCarryBoxMgr::getRandomItemLaunchHeight(const CarryBoxItemSlot* slot) {
    const bool put = mFlags.isOn(Flag::IsPutMarkerEnabled);
    const f32 min = put ? sLaunchParams.put_launch_height_min : sItemLaunchHeightRange[0];
    const f32 max = put ? sLaunchParams.put_launch_height_max : sItemLaunchHeightRange[1];

    return sead::GlobalRandom::instance()->getF32Range(min, max);
}

// NON_MATCHING: pure codegen difference. The random instance pointer is loaded into a different
// register and scheduled one instruction earlier; the calls and values are identical.
f32 PlayerCarryBoxMgr::getRandomItemLaunchGravity(const CarryBoxItemSlot* slot) {
    if (mFlags.isOff(Flag::IsPutMarkerEnabled))
        return sLaunchParams.launch_gravity;

    return sead::GlobalRandom::instance()->getF32Range(sLaunchParams.put_launch_gravity_min,
                                                       sLaunchParams.launch_gravity);
}

f32 PlayerCarryBoxMgr::getItemLaunchHorizontalScale(const CarryBoxItemSlot* slot) {
    if (slot && slot->isPutScatter())
        return sLaunchParams.scatter_launch_horizontal_scale;

    return sLaunchParams.launch_horizontal_scale;
}

// NON_MATCHING: pure codegen difference. The offset parameters are loaded into registers in a
// different order and the three computed components are stored as one pair plus one scalar in the
// opposite order; the loaded values and the arithmetic are identical.
void PlayerCarryBoxMgr::getItemPutOffset(sead::Vector3f* out, s32 num_items, s32 index) {
    if (!out)
        return;

    const s32 n = static_cast<s32>(sead::Mathf::clamp(static_cast<f32>(num_items - 1), 0.0f, 4.0f));
    const sead::Vector3f& offset = mItemPutOffsets[n][index];

    sead::Vector3f result;
    result.x = sLaunchParams.put_offset_scale * offset.x - sLaunchParams.put_offset_x;
    result.y = sLaunchParams.put_offset_scale * offset.y - sLaunchParams.put_offset_y;
    result.z = sLaunchParams.put_offset_scale * offset.z - sLaunchParams.put_offset_z;
    *out = result;
}

// NON_MATCHING: pure codegen difference. The three floats are copied as an 8-byte pair and a
// 4-byte scalar in a different order and through different registers; the bytes copied are
// identical.
void PlayerCarryBoxMgr::getItemUiOffset(sead::Vector3f* out, s32 num_items, s32 index) const {
    if (!out)
        return;

    const s32 n = static_cast<s32>(sead::Mathf::clamp(static_cast<f32>(num_items - 1), 0.0f, 4.0f));
    const sead::Vector3f offset = mItemPutOffsets[n][index];
    memcpy(out, &offset, sizeof(offset));
}

// NON_MATCHING: codegen difference, not a behavioural one. The compiler materialises the selected
// cleanup path in a register and merges the shared tail blocks in a different order, which shifts
// register allocation and the branch layout. The calls, stores and control flow are otherwise
// identical to the original.
void PlayerCarryBoxMgr::handleCarryBoxEventMaybe(s32 event, CarriedItemSlots* slots) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    // Which bookkeeping has to run once the per-event handling is done.
    enum class Action {
        None,
        ReturnItemsToPouch,
        RemoveGrabbedItems,
    };
    Action action = Action::None;

    switch (event) {
    case 0:
        if (mPlayerLink.hasProc() && mCarriedItemSlots)
            mCarriedItemSlots->clearItems(true);
        action = Action::ReturnItemsToPouch;
        break;
    case 1:
        if (mPlayerLink.hasProc() && mCarriedItemSlots == slots) {
            mPlayerLink.reset();
            mCarriedItemSlots = nullptr;
            action = Action::RemoveGrabbedItems;
        }
        break;
    case 2:
        if (mPlayerLink.hasProc() && mCarriedItemSlots == slots) {
            if (ksys::evt::Manager::instance()->hasActiveEvent()) {
                slots->clearItems(true);
                mInactiveSlots.pushBack(slots);
                mPlayerLink.reset();
                mCarriedItemSlots = nullptr;
                action = Action::ReturnItemsToPouch;
            } else {
                slots->clearItems(false);
                mInactiveSlots.pushBack(slots);
                mPlayerLink.reset();
                mCarriedItemSlots = nullptr;
                action = Action::RemoveGrabbedItems;
            }
        } else if (slots) {
            slots->clearItems(false);
            mInactiveSlots.pushBack(slots);
        }
        break;
    case 3:
        if (mPlayerLink.hasProc() && mCarriedItemSlots == slots) {
            ui::showInfoOverlay(35);
            slots->clearItems(true);
            mInactiveSlots.pushBack(slots);
            mPlayerLink.reset();
            mCarriedItemSlots = nullptr;
            action = Action::ReturnItemsToPouch;
        }
        break;
    case 4:
        if (mPlayerLink.hasProc() && mCarriedItemSlots) {
            mCarriedItemSlots->clearItems(true);
            mInactiveSlots.pushBack(mCarriedItemSlots);
            mPlayerLink.reset();
            mCarriedItemSlots = nullptr;
            action = Action::RemoveGrabbedItems;
        }
        break;
    case 5:
    case 8:
        if (mPlayerLink.hasProc() && mCarriedItemSlots == slots) {
            if (ksys::evt::Manager::instance()->hasActiveEvent() ||
                mFlags.isOn(Flag::IsReturningItems)) {
                mCarriedItemSlots->clearItems(true);
                mPlayerLink.reset();
                mCarriedItemSlots = nullptr;
                action = Action::ReturnItemsToPouch;
            } else {
                mCarriedItemSlots->clearItems(false);
                mPlayerLink.reset();
                mCarriedItemSlots = nullptr;
                action = Action::RemoveGrabbedItems;
            }
        }
        break;
    case 6:
        if (mPlayerLink.hasProc() && mCarriedItemSlots == slots) {
            slots->clearItems(false);
            mInactiveSlots.pushBack(slots);
            mPlayerLink.reset();
            mCarriedItemSlots = nullptr;
        }
        break;
    case 7:
        if (mPlayerLink.hasProc() && mCarriedItemSlots) {
            if (mFlags.isOff(Flag::IsReturningItems)) {
                mCarriedItemSlots->clearItems(true);
            } else if (mFlags.isOff(Flag::IsReturningItemsToBox)) {
                mFlags.set(Flag::IsReturningItemsToBox);
            } else {
                mCarriedItemSlots->clearItems(true);
                mFlags.reset(Flag::IsReturningItemsToBox);
                mFlags.reset(Flag::IsReturningItems);
            }
        }
        action = Action::ReturnItemsToPouch;
        break;
    default:
        break;
    }

    if (action != Action::None) {
        if (auto* pause_menu = ui::PauseMenuDataMgr::instance()) {
            if (!pause_menu->isNothingBeingGrabbed()) {
                if (action == Action::RemoveGrabbedItems)
                    pause_menu->removeGrabbedItems();
                else
                    pause_menu->unholdGrabbedItems();
            }
        }

        mSlots.clearItems(true);
        auto* random = sead::GlobalRandom::instance();
        for (auto& dir : mItemPutRotate) {
            dir.set(random->getF32() * 2.0f - 1.0f, random->getF32() * 2.0f - 1.0f,
                    random->getF32() * 2.0f - 1.0f);
        }
    }

    if (event != 7)
        mFlags.reset(Flag::IsReturningItems);
}

// NON_MATCHING: pure codegen difference. Only the player matrix elements that are read are copied
// instead of the whole matrix (which shifts the frame layout), the carry box distance result is
// computed in the source but discarded (the original binary keeps the computation), and the
// identity matrix and effect transform stores are scheduled differently. Every stored value and
// every call is identical to the original.
s32 PlayerCarryBoxMgr::calcPutMarkerMtx() {
    sead::Matrix34f box_mtx;
    {
        ksys::act::ActorLinkConstDataAccess box_accessor;
        if (!ksys::act::acquireActor(&mPlayerLink, &box_accessor) ||
            !box_accessor.getRigidBodyMtx(&box_mtx)) {
            box_mtx = sead::Matrix34f::ident;
        }
    }

    ksys::act::ActorLinkConstDataAccess player_accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&player_accessor);
    const sead::Matrix34f player_mtx = player_accessor.getActorMtx();

    ksys::phys::RayCastBodyQuery ray(nullptr, ksys::phys::GroundHit::HitAll);
    ray.enableLayer(ksys::phys::ContactLayer::EntityGround);
    ray.enableLayer(ksys::phys::ContactLayer::EntityWater);
    ray.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    ray.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    ray.enableLayer(ksys::phys::ContactLayer::EntityObject);
    ray.enableLayer(ksys::phys::ContactLayer::EntityTree);

    {
        ksys::act::ActorLinkConstDataAccess player_base;
        uking::act::PlayerInfo::getPlayerMaybe(&player_base);
        if (uking::act::PlayerBase::checkControllerX(player_base)) {
            if (mFlags.isOn(Flag::IsPutMarkerEnabled)) {
                if (mPutMarkerProgress == 1.0f)
                    mFlags.reset(Flag::IsPutMarkerEnabled);
            } else {
                if (mPutMarkerProgress == 0.0f)
                    mFlags.set(Flag::IsPutMarkerEnabled);
            }
        }
    }

    const f32 progress_target = mFlags.isOn(Flag::IsPutMarkerEnabled) ? 1.0f : 0.0f;
    const f32 progress_delta = 0.1f * ksys::VFR::instance()->getDeltaFrame();
    if (mPutMarkerProgress < progress_target)
        mPutMarkerProgress = sead::Mathf::min(mPutMarkerProgress + progress_delta, progress_target);
    else if (mPutMarkerProgress > progress_target)
        mPutMarkerProgress = sead::Mathf::max(mPutMarkerProgress - progress_delta, progress_target);

    const f32 ray_len = 2.0f + 5.0f * mPutMarkerProgress;

    if (sUseScreenRayForPutDir) {
        sead::Vector2f screen_pos;
        uking::act::scaleByViewportHalfSize(&screen_pos, sead::Vector2f::zero);
        sead::Vector3f dir;
        if (uking::act::calcScreenPosToWorldRayDir(screen_pos, &dir)) {
            dir.y = 0.0f;
            dir.normalize();
            ksys::VFR::chaseVec(&mPutDir, dir, 1.0f);
            mPutDir.normalize();
        }
    } else {
        sead::Vector3f dir;
        dir.set(player_mtx.m[0][2], player_mtx.m[1][2], player_mtx.m[2][2]);
        dir.y = 0.0f;
        dir.normalize();
        ksys::VFR::chaseVec(&mPutDir, dir, 1.0f);
        mPutDir.normalize();
    }

    const sead::Vector3f player_pos(player_mtx.m[0][3], player_mtx.m[1][3], player_mtx.m[2][3]);
    mLaunchTargetPos = player_pos + mPutDir * ray_len;

    // The original code also computes the distance to the carry box; the result is not used but
    // the computation is still present in the binary.
    const sead::Vector3f box_pos = box_mtx.getTranslation();
    const f32 box_dist = (mLaunchTargetPos - box_pos).length();
    (void)box_dist;

    const sead::Vector3f ray_start = player_pos + sead::Vector3f::ey * 1.3f;
    ray.setStartAndEnd(ray_start, mLaunchTargetPos);
    if (!ray.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        ray.setStartAndDisplacementScaled(mLaunchTargetPos, -sead::Vector3f::ey, 7.0f);
        if (ray.worldRayCast(ksys::phys::ContactLayerType::Entity))
            ray.getHitPosition(&mLaunchTargetPos);
    } else {
        ray.getHitPosition(&mLaunchTargetPos);
    }

    if ((mLaunchTargetPos - ray_start).squaredLength() < 1.0f)
        mFlags.set(Flag::IsPutMarkerInRange);
    else
        mFlags.reset(Flag::IsPutMarkerInRange);

    sead::Vector3f normal;
    s32 mode;
    if (ray.hasHit()) {
        ray.getHitNormal(&normal);
        mode = 1;
    } else {
        normal = sead::Vector3f::ey;
        mLaunchTargetPos = ray.getEnd();
        mode = 3;
    }

    ksys::VFR::lerp(&mPutMarkerPos, normal, 0.2f);
    mPutMarkerPos.normalize();

    sead::Vector3f axis = sead::Vector3f::ex.cross(mPutMarkerPos);
    if (axis.length() == 0.0f)
        axis = sead::Vector3f::ez.cross(mPutMarkerPos);
    axis.normalize();
    const sead::Vector3f right = axis.cross(mPutMarkerPos);

    sead::Matrix34f mtx;
    mtx.setBase(0, right);
    mtx.setBase(1, mPutMarkerPos);
    mtx.setBase(2, axis);
    mtx.setTranslation(mLaunchTargetPos);

    mPutMarkerOkEffect.setMtxELink(mtx);
    mPutMarkerNgEffect.setMtxELink(mtx);
    mPutMarkerAirEffect.setMtxELink(mtx);

    return mode;
}

// The original ignores @a mtx: the matrix is built from the actor's Liftable parameters and then
// transformed by the player's matrix.
// NON_MATCHING: purely codegen differences. The order in which the rotation matrix entries and the
// translation components are computed and stored, and the register allocation, differ from the
// original. The arithmetic, control flow and function size are identical.
bool calcPlayerPutCarryBoxMtx(const sead::Matrix34f& mtx, sead::Matrix34f* out,
                              ksys::act::Actor* actor) {
    const auto* param = actor->getParam();
    if (!param)
        return false;

    const auto* gparam = param->getRes().mGParamList;
    if (!gparam)
        return false;

    const auto* liftable = gparam->getLiftable();
    if (!liftable)
        return false;

    const sead::Vector3f& rot = liftable->mLiftRotOffset.ref();
    const sead::Vector3f rot_rad(sead::Mathf::deg2rad(rot.x), sead::Mathf::deg2rad(rot.y),
                                 sead::Mathf::deg2rad(rot.z));
    out->makeRT(rot_rad, sead::Vector3f(0.0f, 0.0f, 0.0f));

    const sead::Vector3f center = liftable->mLiftCenterOffset.ref();
    const sead::Vector3f pos = liftable->mLiftPosOffset.ref();
    const sead::Vector3f offset = sPutPosOffset;

    out->m[0][3] = out->m[0][0] * -center.x - out->m[0][1] * center.y - out->m[0][2] * center.z +
                   center.x + offset.x + pos.x;
    out->m[1][3] = out->m[1][0] * -center.x - out->m[1][1] * center.y - out->m[1][2] * center.z +
                   center.y + offset.y + pos.y;
    out->m[2][3] = out->m[2][0] * -center.x - out->m[2][1] * center.y - out->m[2][2] * center.z +
                   center.z + offset.z + pos.z;

    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);
    *out = accessor.getActorMtx() * *out;

    return true;
}

}  // namespace uking
