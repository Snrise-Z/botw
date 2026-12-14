#include "Game/Actor/Player/actCarriedItemSlots.h"

#include <gsys/gsysModel.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadScopedLock.h>
#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/actActorInstParams.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace uking {

CarriedItemSlots::CarriedItemSlots(ksys::act::BaseProc* proc) : TListNode(this) {
    mBoxActorLink.acquire(proc, false);
}

CarriedItemSlots::~CarriedItemSlots() {
    erase();
    ksys::phys::System::instance()->removeSystemGroupHandler(mSystemGroupHandler2);
}

void CarriedItemSlots::init(sead::Heap* heap, bool is_menu) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    mSystemGroupHandler = ksys::phys::System::instance()->getSystemGroupHandler2(
        ksys::phys::ContactLayerType::Entity, 0);
    mSystemGroupHandler2 = ksys::phys::System::instance()->addSystemGroupHandler(
        ksys::phys::ContactLayerType::Entity, 0);

    for (s32 i = 0; i < 5; ++i) {
        mSlots[i].init(this, i, is_menu, mSystemGroupHandler, heap);
        mFreeSlots.pushBack(&mSlots[i]);
    }

    mFlags.change(Flag::IsMenu, is_menu);
}

// NON_MATCHING: pure codegen difference. The temporary SafeString built for each InstParamPack key
// is assigned a different stack slot than in the original, so the frame-relative operands differ.
// The instruction sequence and calls are identical.
void CarriedItemSlots::requestCreatePlayerPutItemActor(const char* name, sead::Heap* heap) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (mPendingCount > 4)
        return;

    auto& handle = mPendingHandles[mPendingCount];
    if (handle.isAllocatedOrFailed())
        return;

    uking::act::ActorInstParams params;
    params->add(true, "IsPlayerPut");
    params->add(3, "@I");

    if (ksys::act::ActorCreator::instance()->requestCreateActor(name, heap, &handle, &params,
                                                                nullptr, 2)) {
        ++mPendingCount;
    }
}

// NON_MATCHING: pure codegen difference. The inlined RTTI type info used by the actor cast is kept
// in a register and reused, so the address reloads the original performs are omitted, and a few
// registers are allocated differently. The control flow and calls are identical.
bool CarriedItemSlots::updatePendingItemActors() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    bool result = false;
    const bool is_menu = mFlags.isOn(Flag::IsMenu);

    for (s32 i = 0; i < 5; ++i) {
        auto& handle = mPendingHandles[i];
        if (!handle.isAllocatedOrFailed())
            continue;

        if (handle.isProcReady()) {
            auto* slot = mFreeSlots.popBack();
            const s32 index = mUsedSlots.size();
            mUsedSlots.pushBack(slot);

            auto* proc = handle.releaseAndWakeProc();
            auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
            slot->setActor(actor, is_menu, index);

            if (is_menu) {
                sead::Matrix34f mtx = sead::Matrix34f::ident;
                calcItemMtxOnUiActor(&mtx, index);
                actor->setMatrix(mtx, nullptr);
                actor->getModel()->bind(ksys::gfx::System::instance()->getModelSceneAt(1));
                ksys::gfx::UkingModelRenderOptionsMgr::instance()->registerModel(actor->getModel());
                actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::PlayerControl);
            } else {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&mBoxActorLink, &accessor);
                if (actor && accessor.isRegistered())
                    actor->x_15(nullptr, nullptr);
                sead::Matrix34f mtx = accessor.getActorMtx();
                actor->setMatrix(mtx, nullptr);
            }
        }

        if (handle.hasProcCreationFailed())
            handle.deleteProcIfFailed();
        result = true;
    }

    return result;
}

CarryBoxItemSlot* CarriedItemSlots::attachActorToSlot(ksys::act::Actor* actor) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i) {
        if (mUsedSlots[i]->isActor(actor)) {
            mUsedSlots[i]->attachActor(actor);
            mUsedSlots[i]->getBody()->setSystemGroupHandler(mSystemGroupHandler);
            return mUsedSlots[i];
        }
    }

    return nullptr;
}

void CarriedItemSlots::sleepItemActors() {
    for (auto& slot : mSlots)
        slot.sleepActor();
}

void CarriedItemSlots::wakeItemActors() {
    for (auto& slot : mSlots)
        slot.wakeActor();
}

void CarriedItemSlots::removeItemBodiesFromWorld() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i)
        mUsedSlots[i]->removeBodyFromWorld();
}

// NON_MATCHING: pure codegen difference. Because only bit 1 of the manager's flag word is tested,
// the compiler uses a byte load instead of the original's word load. The test and all other code
// are identical.
void CarriedItemSlots::clearItems(bool delete_actor) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (auto& handle : mPendingHandles) {
        if (handle.isAllocatedOrFailed())
            handle.deleteProc();
    }

    mPendingCount = 0;

    CarryBoxItemSlot* slot;
    while ((slot = mUsedSlots.popBack()) != nullptr) {
        slot->release(delete_actor);
        mFreeSlots.pushBack(slot);
    }

    auto* mgr = PlayerCarryBoxMgr::instance();
    if ((mgr && mgr->mFlags.isOn(PlayerCarryBoxMgr::Flag::IsReturningItems)) ||
        ksys::evt::Manager::instance()->hasActiveEvent()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mBoxActorLink, &accessor))
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

bool CarriedItemSlots::deleteBoxActorIfAllSlotsFree() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (!areAllSlotsFree())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mBoxActorLink, &accessor))
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);

    return true;
}

bool CarriedItemSlots::areAllSlotsFree() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (auto& slot : mSlots) {
        if (!slot.finalizeBodyAndIsFree())
            return false;
    }

    return true;
}

bool CarriedItemSlots::calcItemMtx(sead::Matrix34f* out, s32 index) {
    auto* mgr = PlayerCarryBoxMgr::instance();
    if (mgr && mgr->mPlayerLink.hasProc() && mgr->mCarriedItemSlots == this &&
        mgr->isDemoActive()) {
        return calcItemMtxForDemo(out, index);
    }

    if (mFlags.isOn(Flag::IsMenu))
        return calcItemMtxOnUiActor(out, index);

    return calcItemMtxForGame(out, index);
}

bool CarriedItemSlots::isInActiveCarryBoxDemo() const {
    auto* mgr = PlayerCarryBoxMgr::instance();
    if (mgr && mgr->mPlayerLink.hasProc() && mgr->mCarriedItemSlots == this)
        return mgr->isDemoActive();

    return false;
}

}  // namespace uking
