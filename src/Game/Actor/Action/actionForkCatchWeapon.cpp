#include "Game/Actor/Action/actionForkCatchWeapon.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

ForkCatchWeapon::ForkCatchWeapon(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkCatchWeapon::~ForkCatchWeapon() = default;

bool ForkCatchWeapon::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkCatchWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkCatchWeapon::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkCatchWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mIsNoGrabSuccess_s, "IsNoGrabSuccess");
}

void ForkCatchWeapon::calc_() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    auto* target = sead::DynamicCast<ksys::act::Actor>(mTargetActor_d->getProc(nullptr, nullptr));
    if (!as_list->invokeSequenceCallback(69, nullptr, 0, 0, &ksys::as::getASEventForFirstSlot, 0,
                                         true))
        return;

    const bool caught =
        target && !target->isSleep() && sead::IsDerivedFrom<act::Weapon>(target) &&
        !ai::isCatchTargetUncatchable(mTargetActor_d, 999.0f, 999.0f, sead::Mathf::pi(), mActor) &&
        ai::equipWeaponActor(mActor, target, *mWeaponIdx_s);
    if (caught || *mIsNoGrabSuccess_s)
        setFinished();
    else
        setFailed();
}

}  // namespace uking::action
