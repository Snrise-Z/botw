#include "Game/Actor/NPC/actNpc.h"

#include <heap/seadHeap.h>
#include <new>

#include "KingSystem/Physics/Rig/physIkController.h"

namespace uking::act {

// NON_MATCHING: HorseRideInfo's two-level construction is modelled with a single class, so the
// constructor omits the store of the derived class's vtable pointer; the order of a few member
// stores also differs. All other member initialisation matches.
NPC::NPC(const ksys::act::BaseProc::CreateArg& arg)
    : NPCBase(arg), mActorAtk(this), mWeapons(this), mDamageMgr(this) {
    mRideInfo.mOwner = this;
}

// NON_MATCHING: the ride info's links are reset directly instead of through HorseRideInfo's
// destructor, and the compiler coalesces the damage manager's vtable pointer stores; the
// destruction sequence is otherwise identical.
NPC::~NPC() = default;

NPC* NPC::construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) NPC(arg);
}

void NPC::onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) {
    NPCBase::onPreDeleteStart_(arg);
}

// NON_MATCHING: the original calls an unnamed DamageManagerBase helper before the pre-delete
// callbacks (modelled here with clearCallbacks) and the pre-delete callbacks are devirtualised;
// the rest is identical.
void NPC::preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) {
    NPCBase::preDelete2_(arg);

    if (mContactCollector) {
        mContactCollector->free();
        delete mContactCollector;
        mContactCollector = nullptr;
    }

    mActorAtk.free();
    mDamageMgr.clearCallbacks();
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
