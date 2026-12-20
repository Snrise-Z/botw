#include "Game/Actor/Action/actionLastBossSwordWhirlSlashChargeBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

LastBossSwordWhirlSlashChargeBase::LastBossSwordWhirlSlashChargeBase(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

LastBossSwordWhirlSlashChargeBase::~LastBossSwordWhirlSlashChargeBase() = default;

bool LastBossSwordWhirlSlashChargeBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: pure codegen difference. The gravity direction and the extracted directions are
// kept in different registers and stack slots, and the negations and vector loads are scheduled
// in a different order; the computed values and every call are identical.
void LastBossSwordWhirlSlashChargeBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    sead::Vector3f dir = *mTargetPos_d;
    dir -= mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    sead::Vector3f front_dir;
    mActor->getMtx().getBase(front_dir, 2);
    ksys::util::projectOnPlane(&front_dir, front_dir, up);
    front_dir.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, dir, sead::Vector3f::zero);
    mActor->getASList()->setObjectValue(9, 0, sead::Mathf::rad2deg(angle) * axis.y);

    playAS("WhirlSlashCharge", false, 0, 0, -1.0f);

    mTimer.reset(*mChargeTime_s);
    mVFRValue.value = *mInitSpeed_s;
    mVFRValue.prev_value = *mInitSpeed_s;
}

void LastBossSwordWhirlSlashChargeBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void LastBossSwordWhirlSlashChargeBase::loadParams_() {
    getStaticParam(&mChargeTime_s, "ChargeTime");
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: pure codegen difference. The gravity direction is negated and kept in different
// registers and stack slots, and the direction components are loaded with different widths; the
// computed values and every call are identical.
void LastBossSwordWhirlSlashChargeBase::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return setFailed();

    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    sead::Vector3f dir = *mTargetPos_d;
    dir -= mActor->getMtx().getTranslation();
    const f32 dist = dir.normalize();
    ksys::util::projectOnPlane(&dir, dir, up);

    uking::act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.16f, sead::Mathf::pi2(),
                                       0.0f);

    sead::Vector3f front_dir;
    mActor->getMtx().getBase(front_dir, 2);

    mVFRValue *= 0.9f;
    mVFRValue.setToMin(dist * 0.7f);
    mVFRValue.updateStats();

    uking::act::setCharacterControllerMoveSpeedAndVelocity(cc, front_dir, mVFRValue.value);
    uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);

    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();
}

}  // namespace uking::action
