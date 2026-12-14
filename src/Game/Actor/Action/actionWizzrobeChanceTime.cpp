#include "Game/Actor/Action/actionWizzrobeChanceTime.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

WizzrobeChanceTime::WizzrobeChanceTime(const InitArg& arg)
    : HoverBase(arg), mTimer(mActor, 0.0f, 0.0f) {}

// NON_MATCHING: our compiler elides the vtable pointer store in the derived destructor and
// tail-calls the base destructor instead; the original stores the vtable pointer first. The
// destruction sequence is otherwise identical.
WizzrobeChanceTime::~WizzrobeChanceTime() = default;

bool WizzrobeChanceTime::init_(sead::Heap* heap) {
    return HoverBase::init_(heap);
}

void WizzrobeChanceTime::enter_(ksys::act::ai::InlineParamPack* params) {
    HoverBase::enter_(params);

    if (!mASName_s.isEmpty())
        playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    if (*mDefaultCounter_s <= 0.0f)
        setFinished();
    else
        mTimer.reset(*mDefaultCounter_s);
}

void WizzrobeChanceTime::leave_() {
    HoverBase::leave_();
}

void WizzrobeChanceTime::loadParams_() {
    HoverBase::loadParams_();
    getStaticParam(&mDefaultCounter_s, "DefaultCounter");
    getStaticParam(&mDamageCounter_s, "DamageCounter");
    getStaticParam(&mASName_s, "ASName");
}

void WizzrobeChanceTime::calc_() {
    HoverBase::calc_();

    if (isFinished() || isFailed())
        return;

    auto* mgr2 = static_cast<act::DamageManagerBase*>(nullptr);
    auto* mgr = act::getDamageMgrDerived(mActor);
    if (mgr && mgr->isCounterState() && (mgr2 = act::getDamageMgrDerived(mActor)) &&
        mgr2->isCounterState()) {
        if (static_cast<u32>(mgr2->getField50()) <= 2)
            mTimer.reset(*mDamageCounter_s);
        else
            setFinished();
    } else {
        mTimer.update();
        if (mTimer.getValue() <= sead::Mathf::epsilon())
            setFinished();
    }
}

}  // namespace uking::action
