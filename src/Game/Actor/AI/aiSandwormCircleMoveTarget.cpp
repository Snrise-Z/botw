#include "Game/Actor/AI/aiSandwormCircleMoveTarget.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

SandwormCircleMoveTarget::SandwormCircleMoveTarget(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mReverseCooldown(mActor, 0.0f, 0.0f) {}

SandwormCircleMoveTarget::~SandwormCircleMoveTarget() = default;

bool SandwormCircleMoveTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SandwormCircleMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void SandwormCircleMoveTarget::changeToApproachChildOnNavMesh() {
    const auto query_target = [this](sead::Vector3f* nearest) {
        const auto target = *mTargetPos_d;
        auto* nav = mActor->getNavMeshCharacter();
        return nav && nav->queryNearestPosition(nearest, target, 3.6f).isValid();
    };
    if (sead::Vector3f nearest; query_target(&nearest)) {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(nearest, "TargetPos", -1);
        changeChild("近づき", &params);
        return;
    }

    const auto fallback = *mTargetPos_d;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(fallback, "TargetPos", -1);
    changeChild("近づき", &params);
    setFailed();
}

void SandwormCircleMoveTarget::changeToMoveAwayChildAtCirclePos() {
    sead::Vector3f pos;
    calcCircleTargetPos(&pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("遠ざかり", &params);
}

void SandwormCircleMoveTarget::updateCircleRadius() {
    if (sead::Mathf::equalsEpsilon(mCircleRadius, *mRadius_s))
        return;
    if (mIsOnNavMesh)
        ksys::VFR::lerp(&mCircleRadius, *mRadius_s, 0.05f, 1.0f);
    else
        ksys::VFR::lerp(&mCircleRadius, *mRadius_s, 0.05f, 0.5f);
}

void SandwormCircleMoveTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SandwormCircleMoveTarget::loadParams_() {
    getStaticParam(&mDirection_s, "Direction");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mRadiusMargin_s, "RadiusMargin");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mFrontCheckLength_s, "FrontCheckLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
