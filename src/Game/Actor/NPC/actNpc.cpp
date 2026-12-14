#include "Game/Actor/NPC/actNpc.h"

#include <heap/seadHeap.h>
#include <new>

#include "KingSystem/Physics/Rig/physIkController.h"

namespace uking::act {

// NON_MATCHING: the compiler merges some redundant stores that the original keeps (zeroing part
// of the callback-slot region, reloading the zero vector) and orders a few stores differently;
// the not-yet-modelled polymorphic member at 0x1028 also has no vtable pointer store.
NPC::NPC(const ksys::act::BaseProc::CreateArg& arg)
    : NPCBase(arg), mActorAtk(this), mWeapons(this), mDamageMgr(this), mRideInfo(this),
      mPartsActorList(this) {}

// NON_MATCHING: the compiler coalesces the damage manager's primary and secondary vtable pointer
// stores because its base destructors are trivial; the destruction sequence is otherwise
// identical.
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

}  // namespace uking::act
