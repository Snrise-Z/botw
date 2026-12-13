#include "Game/Actor/Action/actionTeleportForceApperPosition.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

TeleportForceApperPosition::TeleportForceApperPosition(const InitArg& arg) : TeleportBase(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
TeleportForceApperPosition::~TeleportForceApperPosition() {
    mHideEffectName_s.~SafeStringBase();
}

bool TeleportForceApperPosition::init_(sead::Heap* heap) {
    return TeleportBase::init_(heap);
}

void TeleportForceApperPosition::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mHideEffectName_s.isEmpty() &&
        !mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Invisible)) {
        ksys::xlink::xlinkSearchAndEmit(mActor, mHideEffectName_s.cstr(),
                                        ksys::xlink::SearchType::Both, nullptr);
    }

    TeleportBase::enter_(params);

    mTimer.reset(*mArriveAtTargetTimeOut_s);
    mIsTeleporting = false;
}

void TeleportForceApperPosition::leave_() {
    TeleportBase::leave_();
}

void TeleportForceApperPosition::loadParams_() {
    TeleportBase::loadParams_();
    getStaticParam(&mArriveAtTargetTimeOut_s, "ArriveAtTargetTimeOut");
    getStaticParam(&mArriveAtTargetRange_s, "ArriveAtTargetRange");
    getStaticParam(&mIsArriveAtTarget_s, "IsArriveAtTarget");
    getStaticParam(&mHideEffectName_s, "HideEffectName");
    getDynamicParam(&mAppearPosition_d, "AppearPosition");
}

void TeleportForceApperPosition::calc_() {
    if (!mIsTeleporting)
        TeleportBase::calc_();

    if (!*mIsArriveAtTarget_s)
        return;
    if (!mFlags.isOn(Flag::Finished))
        return;

    const sead::Vector3f* appear_pos = getTeleportPos();
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const f32 dx = appear_pos->x - actor_pos.x;
    const f32 dz = appear_pos->z - actor_pos.z;
    const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);

    mTimer.update();

    if (mTimer.value <= sead::Mathf::epsilon()) {
        onTeleportEnd();
        mIsTeleporting = false;
    } else if (distance >= *mArriveAtTargetRange_s) {
        moveToPosAndFaceLookAtPos(getTeleportPos(), getLookAtPos());
        mIsTeleporting = true;
    } else {
        onTeleportEnd();
        mIsTeleporting = false;
    }
}

sead::Vector3f* TeleportForceApperPosition::getTargetPos() {
    return mAppearPosition_d;
}

sead::Vector3f* TeleportForceApperPosition::getTeleportPos() {
    return mAppearPosition_d;
}

s32 TeleportForceApperPosition::getWaitTimeRand() {
    return *mTimeRand_s;
}

bool TeleportForceApperPosition::isFinished() const {
    if (!mFlags.isOn(Flag::Finished))
        return false;
    return !mIsTeleporting;
}

}  // namespace uking::action
