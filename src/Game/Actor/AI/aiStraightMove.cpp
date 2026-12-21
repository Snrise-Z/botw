#include "Game/Actor/AI/aiStraightMove.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

StraightMove::StraightMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

StraightMove::~StraightMove() = default;

bool StraightMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StraightMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    sead::Vector3f pos;
    calcRandomMoveTargetPos(pos, 0.0f, *mAngleLimit_s, *mDistanceMin_s, *mDistanceMax_s);
    changeToMove(pos);
}

void StraightMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void StraightMove::calc_() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    if (!child->isFinished() && !child->isFailed())
        return;

    if (child->isFailed()) {
        if (!*mIsRetryMove_s) {
            setFailed();
            return;
        }

        // The move failed; try again with the wider retry angle range.
        sead::Vector3f pos;
        calcRandomMoveTargetPos(pos, *mRetryAngleMin_s, *mRetryAngleMax_s, *mDistanceMin_s,
                                *mDistanceMax_s);
        changeToMove(pos);
    } else {
        setFinished();
    }
}

void StraightMove::loadParams_() {
    getStaticParam(&mAngleLimit_s, "AngleLimit");
    getStaticParam(&mDistanceMax_s, "DistanceMax");
    getStaticParam(&mDistanceMin_s, "DistanceMin");
    getStaticParam(&mRetryAngleMax_s, "RetryAngleMax");
    getStaticParam(&mRetryAngleMin_s, "RetryAngleMin");
    getStaticParam(&mIsRetryMove_s, "IsRetryMove");
}

// NON_MATCHING: only codegen differs: the compiler keeps the negated gravity vector in its stack
// slot between the normalisation steps, so the vector is negated before its length is computed,
// and the actor's position is kept in floating-point registers instead of a stack slot; the
// target position that is computed is identical.
void StraightMove::calcRandomMoveTargetPos(sead::Vector3f& pos, f32 angle_min, f32 angle_max,
                                           f32 dist_min, f32 dist_max) {
    const sead::Vector3f base_pos = mActor->getMtx().getTranslation();

    auto* random = sead::GlobalRandom::instance();
    f32 angle = angle_min + (sead::Mathf::max(angle_min, angle_max) - angle_min) * random->getF32();
    // The angle is turned to either side; the original takes the sign from bit 1 of a random
    // value.
    const s32 angle_sign = static_cast<s32>(random->getU32() & 2) - 1;
    const f32 dist =
        dist_min + (sead::Mathf::max(dist_min, dist_max) - dist_min) * random->getF32();
    angle *= static_cast<f32>(angle_sign);

    sead::Vector3f dir = mActor->getMtx().getBase(2);

    sead::Vector3f up;
    uking::act::getActorGravity(&up, mActor);
    up = -up;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    ksys::util::projectOnPlane(&dir, dir, up);
    sead::rotateY(&dir, angle);
    dir.normalize();

    pos = base_pos + dir * dist;
}

void StraightMove::changeToMove(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    params.addVec3(pos, "MoveAwayFromPos", -1);
    changeChild("移動", &params);
}

}  // namespace uking::ai
