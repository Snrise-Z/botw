#include "Game/Actor/NPC/actNpc.h"

#include <heap/seadHeap.h>
#include <new>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/Rig/physIkController.h"

namespace uking::act {

namespace {

/// Set once the NPC has started riding the actor linked by mRideActorLink, either by attaching
/// itself to that actor's rideable component or through its ride information.
constexpr u32 cFlagRideActorAttached = 1 << 16;

}  // namespace

// NON_MATCHING: the compiler merges some redundant stores that the original keeps (the
// mProcLinkSlots array zeroing, reloading the zero vector) and orders a few stores differently.
NPC::NPC(const ksys::act::BaseProc::CreateArg& arg)
    : NPCBase(arg), mActorAtk(this), mWeapons(this), mDamageMgr(this), mRideInfo(this),
      mPartsActorList(this) {}

// NON_MATCHING: the compiler eliminates the damage manager's primary and secondary base vtable
// pointer stores as dead stores after inlining ~DamageMgrNPC; the destruction sequence is
// otherwise identical.
NPC::~NPC() = default;

NPC* NPC::construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) NPC(arg);
}

void NPC::onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) {
    NPCBase::onPreDeleteStart_(arg);
}

// NON_MATCHING: the pre-delete callbacks are devirtualised and the pre-delete2 dispatch is
// elided because DamageMgrNPC does not override it; the rest is identical.
void NPC::preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) {
    NPCBase::preDelete2_(arg);

    if (mContactCollector) {
        mContactCollector->free();
        delete mContactCollector;
        mContactCollector = nullptr;
    }

    mActorAtk.free();
    mDamageMgr.deleteCallbacks();
    mDamageMgr.preDelete1();
    mDamageMgr.preDelete2();

    mShopData.freeItemBuffer();

    delete[] mCurveSpeedParams;
    mCurveSpeedParams = nullptr;
    mNumCurveSpeedParams = 0;

    if (mIkController) {
        ksys::phys::destroyIkController(mIkController);
        mIkController = nullptr;
    }
}

bool NPC::startPreparingForPreDelete_() {
    if ((mFlags & cFlagRideActorAttached) == 0) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mRideActorLink, &accessor))
            accessor.deleteEx(ksys::act::BaseProc::DeleteReason::Normal);
    } else if (!mRideInfo.mRiddenActorLink.isAccessingSpecifiedProcUnsafe(mRideInfo.mOwner)) {
        if (auto* actor = sead::DynamicCast<ksys::act::Actor>(
                mRideInfo.mRiddenActorLink.getProc(nullptr, mRideInfo.mOwner))) {
            actor->deleteEx(ksys::act::Actor::DeleteType::Normal,
                            ksys::act::BaseProc::DeleteReason::Normal);
        }
    }

    return Actor::prepareForPreDelete();
}

}  // namespace uking::act
