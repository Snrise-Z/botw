#include "Game/Actor/Action/actionAnimeDrivenTurn.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

AnimeDrivenTurn::AnimeDrivenTurn(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AnimeDrivenTurn::~AnimeDrivenTurn() = default;

bool AnimeDrivenTurn::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

static inline f32 getTurnAngle(f32* side, const ksys::phys::CharacterController* cc,
                               const sead::Vector3f& target) {
    sead::Vector3f pos;
    cc->getCurrentRigidBodyPosition(&pos);
    sead::Vector3f dir = target - pos;
    dir.y = 0.0f;
    dir.normalize();
    const auto& velocity = cc->mVelocity;
    if (dir.isNan() || dir == sead::Vector3f(0.0f, 0.0f, 0.0f))
        dir = velocity;

    const f32 angle = sead::Mathf::acos(sead::Mathf::clamp(dir.dot(velocity), -1.0f, 1.0f));
    *side = dir.z * velocity.x - dir.x * velocity.z >= 0.0f ? 1.0f : -1.0f;
    return angle;
}

static inline void setTurnAngle(ksys::as::ASList* as_list, f32 angle) {
    as_list->setObjectValue(1, 0, 0.0f);
    as_list->setObjectValue(2, 0, 0.0f);
    as_list->setObjectValue(9, 0, -sead::Mathf::rad2deg(angle));
}

// NON_MATCHING: Clang reorders the position loads and swaps operands of each multiplication in
// the dot product without regrouping the sum. It inverts the upper clamp and pairs timer stores.
void AnimeDrivenTurn::enter_(ksys::act::ai::InlineParamPack*) {
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    if (!as_list || !cc) {
        setFailed();
        return;
    }

    sead::Matrix34f transform;
    cc->getRigidBodyTransform(&transform);
    cc->setRequestedVelocity(transform.getBase(2));

    f32 side;
    f32 angle = getTurnAngle(&side, cc, *mTargetPos_d);
    angle = sead::Mathf::clamp(angle, 0.0f, *mRotateAngleMax_s);
    if (angle <= *mFinishAngleRange_s) {
        setFinished();
        return;
    }

    setTurnAngle(as_list, side * angle);
    mFinishPending = false;

    const s32 frames = *mAllowChangeableFrame_s;
    if (frames >= 0) {
        mTurnTimer.reset(frames + 0.5f);
        if (mTurnTimer.value < 1.0f)
            mFlags.set(Flag::Changeable);
    } else {
        mTurnTimer.reset(frames, 0.0f);
    }

    if (mASKeyName_s.isEmpty()) {
        setFailed();
        return;
    }
    if (*mIsIgnoreSameAS_s && as_list->getCurrentASName(0, 0) == mASKeyName_s)
        return;

    as_list->startAnimationMaybe(-1.0f, -1.0f, mASKeyName_s, 0, 0, true);
    if (mActor->getModel())
        mActor->getASList()->setAnimDrivenBoneName(mTargetBone_s);
}

void AnimeDrivenTurn::updateTurnTimer() {
    mTurnTimer.update();
    if (mTurnTimer.hasEnded(0.0f))
        mFlags.set(Flag::Changeable);
}

void AnimeDrivenTurn::leave_() {
    ksys::act::ai::Action::leave_();
}

void AnimeDrivenTurn::loadParams_() {
    getStaticParam(&mAllowChangeableFrame_s, "AllowChangeableFrame");
    getStaticParam(&mAnimPlayRate_s, "AnimPlayRate");
    getStaticParam(&mFinishAngleRange_s, "FinishAngleRange");
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mIsAllowAnimeDrivenNoChangeAS_s, "IsAllowAnimeDrivenNoChangeAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the position loads and dot product factors are exchanged as in enter_. The
// upper clamp uses an extra temporary and the opposite branch, also retaining unordered values.
void AnimeDrivenTurn::calc_() {
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    if (!as_list || !cc) {
        setFailed();
        return;
    }

    updateTurnTimer();
    if (mASKeyName_s == as_list->getCurrentASName(0, 0) && isFinishedAS(0, 0))
        setFinished();

    if (isFinished() || isFailed()) {
        act::applyAnimDrivenMotionToCharacterControllerScaled(as_list, cc, 1.0f);
        return;
    }

    f32 side;
    const f32 angle = getTurnAngle(&side, cc, *mTargetPos_d);
    const f32 turn = sead::Mathf::clamp(angle, 0.0f, *mRotateAngleMax_s);
    if (as_list->invokeSequenceCallback(0x16, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                        true)) {
        if (*mIsAllowAnimeDrivenNoChangeAS_s)
            act::applyAnimDrivenMotionToCharacterControllerScaled(as_list, cc, 1.0f);
        if (angle <= *mFinishAngleRange_s)
            mFinishPending = true;
        return;
    }

    // Once in range during the hold event, finish as soon as that event ends.
    if (angle <= *mFinishAngleRange_s || mFinishPending) {
        act::applyAnimDrivenMotionToCharacterControllerScaled(as_list, cc, 1.0f);
        mFinishPending = false;
        setFinished();
        return;
    }

    setTurnAngle(as_list, side * turn);
    act::applyAnimDrivenMotionToCharacterControllerScaled(as_list, cc, 1.0f);
}

}  // namespace uking::action
