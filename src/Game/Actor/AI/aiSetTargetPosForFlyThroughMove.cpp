#include "Game/Actor/AI/aiSetTargetPosForFlyThroughMove.h"

#include <math/seadMathCalcCommon.h>

#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

SetTargetPosForFlyThroughMove::SetTargetPosForFlyThroughMove(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

SetTargetPosForFlyThroughMove::~SetTargetPosForFlyThroughMove() = default;

bool SetTargetPosForFlyThroughMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SetTargetPosForFlyThroughMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("移動", &pack);
}

void SetTargetPosForFlyThroughMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SetTargetPosForFlyThroughMove::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動")) {
            if (child->isFinished()) {
                calcFlyThroughPos(&mFlyThroughPos);
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(mFlyThroughPos, "TargetPos", -1);
                changeChild("通過移動", &pack);
            } else {
                setFailed();
            }
        } else if (child->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    } else if (child->isChangeable() && isCurrentChild("移動")) {
        const sead::Vector3f delta = mActor->getMtx().getTranslation() - *mTargetPos_d;
        if (delta.length() <= *mTargetPosFixDist_s) {
            calcFlyThroughPos(&mFlyThroughPos);
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mFlyThroughPos, "TargetPos", -1);
            changeChild("通過移動", &pack);
        }
    }

    if (isCurrentChild("通過移動"))
        getCurrentChild()->setDynamicParam(mFlyThroughPos, "TargetPos");
    else
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

// NON_MATCHING: pure codegen difference. The compiler assigns the intermediate values to
// different registers and orders a few loads and stores differently, so the function ends up a
// few bytes shorter; the computed values and the call sequence are identical.
void SetTargetPosForFlyThroughMove::calcFlyThroughPos(sead::Vector3f* out) {
    const sead::Vector3f& target = *mTargetPos_d;
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir = target;
    dir -= actor_pos;
    dir.normalize();

    sead::Vector3f pos = target;
    pos += dir * *mThroughDist_s;

    sead::Vector3f hit_pos;
    sead::Vector3f hit_normal;
    sead::Vector3f result;
    if (uking::act::raycastEntityGroundObjectRopeWithYOffset(actor_pos, pos, 0, &hit_pos,
                                                             &hit_normal, nullptr, 0.0f)) {
        sead::Vector3f dir_on_plane;
        ksys::util::projectOnPlane(&dir_on_plane, dir, hit_normal);

        // The original also computes the component of the direction along the hit normal here,
        // even though the result is not used.
        sead::Vector3f normal_component;
        ksys::util::projectOnNormal(&normal_component, dir, hit_normal);

        const float hit_dist = (hit_pos - actor_pos).squaredLength();
        const float pos_dist = (pos - actor_pos).squaredLength();
        const float dist = sead::Mathf::sqrt(pos_dist - hit_dist);
        result = hit_pos + dir_on_plane * dist;
    } else {
        result = pos;
    }

    *out = result;
}

bool SetTargetPosForFlyThroughMove::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool SetTargetPosForFlyThroughMove::isFinished() const {
    return getCurrentChild()->isFinished();
}

void SetTargetPosForFlyThroughMove::loadParams_() {
    getStaticParam(&mTargetPosFixDist_s, "TargetPosFixDist");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
