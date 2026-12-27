#include "Game/Actor/AI/aiRailMoveWithClose.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshLoadMgr.h"

namespace uking::ai {

RailMoveWithClose::RailMoveWithClose(const InitArg& arg) : BezierRailMove(arg) {}

RailMoveWithClose::~RailMoveWithClose() = default;

bool RailMoveWithClose::init_(sead::Heap* heap) {
    return BezierRailMove::init_(heap);
}

void RailMoveWithClose::enter_(ksys::act::ai::InlineParamPack* params) {
    BezierRailMove::enter_(params);
}

void RailMoveWithClose::startRailMove() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f rail_pos;
    f32 progress = 0.0f;
    if (getNearestRailPos(&progress, &rail_pos, pos))
        startRailAtPosForward(this, progress);

    if (!mRailMover.hasRail())
        changeToStopAtCurrentPos();
    else if ((rail_pos - pos).length() > *mOnRailDistance_s)
        changeToHeadForRail(rail_pos, pos);
    else
        changeToNextRailMove();
}

void RailMoveWithClose::changeToHeadForRail(const sead::Vector3f& target,
                                            const sead::Vector3f& start) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target, "TargetPos", -1);
    params.addVec3(target, "DynTargetPos", -1);
    params.addVec3(start, "DynStartPos", -1);
    changeChild("レールに向かう", &params);
}

void RailMoveWithClose::calc_() {
    BezierRailMove::calc_();
    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("レールに向かう")) {
        if (getCurrentChild()->isFinished()) {
            changeToNextRailMove();
            return;
        }

        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        auto* loader = ksys::phys::HavokAI::instance()->getNavMeshLoadMgr();
        if (!loader || loader->isReadyAt(pos)) {
            setFailed();
            return;
        }

        // While the nav mesh loads, retry from the nearest point to the actor's new position.
        f32 progress = 0.0f;
        auto rail_pos = pos;
        if (getNearestRailPos(&progress, &rail_pos, pos))
            startRailAtPosForward(this, progress);
        changeToHeadForRail(rail_pos, pos);
    }
}

f32 RailMoveWithClose::calcRailMoveSpeed() {
    sead::Vector3f pos;
    getRailMovePos(&pos);
    const f32 distance = (mActor->getMtx().getTranslation() - pos).length();
    const f32 ratio = (distance - *mOnRailDistance_s) / (*mFarDistance_s - *mOnRailDistance_s);
    const f32 rate = sead::Mathf::clamp(ratio, 0.0f, 1.0f);
    const f32 speed = *mSpeed_s;
    return (1.0f - rate) * speed;
}

void RailMoveWithClose::leave_() {
    BezierRailMove::leave_();
}

void RailMoveWithClose::loadParams_() {
    BezierRailMove::loadParams_();
    getStaticParam(&mOnRailDistance_s, "OnRailDistance");
    getStaticParam(&mFarDistance_s, "FarDistance");
    getStaticParam(&mSpeed_s, "Speed");
}

}  // namespace uking::ai
