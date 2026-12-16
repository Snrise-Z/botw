#include "Game/Actor/AI/aiEscapeOppositeToTargetInWater.h"

#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EscapeOppositeToTargetInWater::EscapeOppositeToTargetInWater(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

EscapeOppositeToTargetInWater::~EscapeOppositeToTargetInWater() = default;

bool EscapeOppositeToTargetInWater::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EscapeOppositeToTargetInWater::enter_(ksys::act::ai::InlineParamPack* params) {
    mStartPos = mActor->getMtx().getTranslation();

    calcEscapeTargetPos();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mEscapeTargetPos, "TargetPos", -1);
    pack.addVec3(*mTargetPos_d, "MoveAwayFromPos", -1);
    changeChild("移動", &pack);
}

void EscapeOppositeToTargetInWater::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動")) {
            changeChild("待機");
            return;
        }
        if (isCurrentChild("待機")) {
            setFinished();
            return;
        }
    }

    if (!isCurrentChild("移動"))
        return;

    const sead::Vector3f diff = mActor->getMtx().getTranslation() - mStartPos;
    if (diff.squaredLength() > *mRunAwayDistanceMax_s * *mRunAwayDistanceMax_s)
        changeChild("待機");
}

// NON_MATCHING: pure codegen difference. The generated code performs the same floating-point
// operations in the same order, but it keeps the x and z components in the opposite scratch
// variables and interleaves the field loads and stores of the final position differently.
void EscapeOppositeToTargetInWater::calcEscapeTargetPos() {
    sead::Vector3f dir = mStartPos - *mTargetPos_d;
    dir.y = 0.0f;
    dir.normalize();

    const f32 vertical = *mAllowRandAngleVertical_s;
    const f32 horizontal = *mAllowRandAngleHorizontal_s;
    const f32 vertical_angle =
        (vertical + vertical) * sead::GlobalRandom::instance()->getF32() - vertical;
    const f32 horizontal_angle =
        (horizontal + horizontal) * sead::GlobalRandom::instance()->getF32() - horizontal;

    sead::Matrix33f rotation;
    rotation.makeR({vertical_angle, horizontal_angle, 0.0f});
    dir.rotate(rotation);
    dir.y = -(*mDivePercent_s);
    dir.normalize();

    mEscapeTargetPos = mStartPos;
    mEscapeTargetPos += dir * *mRunAwayDistanceMax_s;
}

void EscapeOppositeToTargetInWater::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EscapeOppositeToTargetInWater::loadParams_() {
    getStaticParam(&mRunAwayDistanceMax_s, "RunAwayDistanceMax");
    getStaticParam(&mAllowRandAngleVertical_s, "AllowRandAngleVertical");
    getStaticParam(&mAllowRandAngleHorizontal_s, "AllowRandAngleHorizontal");
    getStaticParam(&mDivePercent_s, "DivePercent");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
