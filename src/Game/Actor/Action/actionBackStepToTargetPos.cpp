#include "Game/Actor/Action/actionBackStepToTargetPos.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

BackStepToTargetPos::BackStepToTargetPos(const InitArg& arg) : BackStepToTarget(arg) {}

BackStepToTargetPos::~BackStepToTargetPos() = default;

bool BackStepToTargetPos::init_(sead::Heap* heap) {
    return BackStepToTarget::init_(heap);
}

void BackStepToTargetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getMtx().getTranslation(mStartPos);
    BackStepToTarget::enter_(params);
}

void BackStepToTargetPos::leave_() {
    BackStepToTarget::leave_();
}

void BackStepToTargetPos::loadParams_() {
    BackStepToTarget::loadParams_();
    getStaticParam(&mIsJumpHeightFromHigherPos_s, "IsJumpHeightFromHigherPos");
    getStaticParam(&mStartAS_s, "StartAS");
    getStaticParam(&mLoopAS_s, "LoopAS");
    getStaticParam(&mPreLandAS_s, "PreLandAS");
    getStaticParam(&mEndAS_s, "EndAS");
}

void BackStepToTargetPos::calc_() {
    BackStepToTarget::calc_();
}

void BackStepToTargetPos::playStartAS() {
    playAS(mStartAS_s.cstr(), false, 0, 0, -1.0f);
}

void BackStepToTargetPos::playLoopAS() {
    playAS(mLoopAS_s.cstr(), false, 0, 0, -1.0f);
}

void BackStepToTargetPos::playPreLandAS() {
    playAS(mPreLandAS_s.cstr(), true, 0, 0, -1.0f);
}

void BackStepToTargetPos::playEndAS() {
    playAS(mEndAS_s.cstr(), true, 0, 0, -1.0f);
}

void BackStepToTargetPos::getDirToTarget(sead::Vector3f* out, const sead::Vector3f& up) {
    ksys::util::projectOnPlane(out, mStartPos - *mTargetPos_d, up);
    out->normalize();
}

// NON_MATCHING: the adjusted height is computed early and selected without a branch.
f32 BackStepToTargetPos::getJumpHeight() {
    if (!*mIsJumpHeightFromHigherPos_s)
        return *mJumpHeight_s;

    const f32 target_y = mTargetPos_d->y;
    const f32 height = *mJumpHeight_s;
    if (mStartPos.y >= target_y)
        return height;
    return target_y + height - mStartPos.y;
}

}  // namespace uking::action
