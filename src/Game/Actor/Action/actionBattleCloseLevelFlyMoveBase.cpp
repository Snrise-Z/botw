#include "Game/Actor/Action/actionBattleCloseLevelFlyMoveBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

// NON_MATCHING: the address of the first VFRValue member is computed earlier and kept across the
// other member initialisers, so the stack frame is one slot larger; the constructors that are
// called and their order are identical.
BattleCloseLevelFlyMoveBase::BattleCloseLevelFlyMoveBase(const InitArg& arg)
    : ksys::act::ai::Action(arg), mFlyHeightMinChecker(this) {}

BattleCloseLevelFlyMoveBase::~BattleCloseLevelFlyMoveBase() = default;

bool BattleCloseLevelFlyMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: The normalized up vector is kept in registers longer across the horizontal speed
// calculation.
void BattleCloseLevelFlyMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    auto* cc = actor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    mCCAccessor.changeMotionType(cc, ksys::act::MotionType::Hover);
    auto up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up.set(0.0f, 1.0f, 0.0f);

    const auto& velocity = actor->getVelocity();
    mHorizontalSpeed.value = sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
    mHorizontalSpeed.prev_value = mHorizontalSpeed.value;
    mVerticalSpeed.value = velocity.y;
    mVerticalSpeed.prev_value = velocity.y;
    mTurnSpeed.value = ksys::util::absDot(actor->getAngVelocity(), up);
    mTurnSpeed.prev_value = mTurnSpeed.value;
    act::getActorRotationMatrix(&mRotation, actor);
    cc->resetMovementState();
    act::setCharacterControllerMoveSpeedPerFrame(cc, mHorizontalSpeed.value);
    mAvoidanceOffset.set(0.0f, 0.0f, 0.0f);
    mFlags.set(Flag::Changeable);
    mFlyHeightMinChecker.reset();
}

void BattleCloseLevelFlyMoveBase::leave_() {
    auto* actor = mActor;
    mCCAccessor.resetRigidBodyMotion(actor);
    mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(actor));
    mFlyHeightMinChecker.leave();
}

void BattleCloseLevelFlyMoveBase::loadParams_() {
    getStaticParam(&mXZSpeed_s, "XZSpeed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mHorizontalFinRadius_s, "HorizontalFinRadius");
    getStaticParam(&mVerticalFinLength_s, "VerticalFinLength");
    getStaticParam(&mTargetHeightOffset_s, "TargetHeightOffset");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mDownSpeed_s, "DownSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    mFlyHeightMinChecker.loadParams();
}

void BattleCloseLevelFlyMoveBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
