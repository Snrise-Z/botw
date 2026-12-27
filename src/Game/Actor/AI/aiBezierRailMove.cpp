#include "Game/Actor/AI/aiBezierRailMove.h"

#include "Game/Actor/AI/aiRailMoveTarget.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

BezierRailMove::BezierRailMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BezierRailMove::~BezierRailMove() = default;

bool BezierRailMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void BezierRailMove::setupRailMove() {}

void BezierRailMove::getRailMovePos(sead::Vector3f* out) const {
    *out = mRailMover.getPosition();
}

void BezierRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mRailMover.setRail(getRail(), 0.0f);
    mRailMover.setDirection(1);
    startRailMove();
}

void BezierRailMove::calc_() {
    if (isFinished() || isFailed())
        return;
    if (!mRailMover.hasRail()) {
        setFailed();
        return;
    }

    if (isCurrentChild("移動")) {
        advanceRailPos();
        const auto front_dir = mRailMover.calcFrontDir();
        const auto& target = mRailMover.getCurrentPosition();
        getCurrentChild()->setDynamicParam(target, "TargetPos");
        getCurrentChild()->setDynamicParam(target, "DynTargetPos");
        getCurrentChild()->setDynamicParam(front_dir, "FrontDir");
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("停止")) {
            changeToNextRailMove();
        } else if (isCurrentChild("移動")) {
            if (s32(getRailPointProgress()) != s32(mRailMover.getStartProgress()) ||
                mRailMover.isAtEnd()) {
                onReachRailPoint();
            } else {
                changeToMove();
            }
        } else if (isCurrentChild("停止点移動")) {
            onReachRailPoint();
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("移動")) {
            if ((s32(getRailPointProgress()) != s32(mRailMover.getStartProgress()) ||
                 mRailMover.isAtEnd()) &&
                mRailMover.getRail()->getPointWaitFrame(s32(getRailPointProgress())) > 0.0f) {
                changeToMoveToStopPoint();
            }
        } else {
            // A changeable stop is queried, but only a finished or failed stop advances the rail.
            isCurrentChild("停止");
        }
    }
}

void BezierRailMove::changeToNextRailMove() {
    advanceRailPos();
    changeToMoveByRailType();
}

void BezierRailMove::changeToMove() {
    const RailMoveTarget move{mRailMover};
    const auto front_dir = move.front_dir;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(move.getPosition(), "TargetPos", -1);
    params.addVec3(move.getPosition(), "DynTargetPos", -1);
    params.addVec3(mRailMover.getPosition(), "DynStartPos", -1);
    params.addVec3(front_dir, "FrontDir", -1);
    changeChild("移動", &params);
}

void BezierRailMove::changeToMoveToStopPoint() {
    sead::Vector3f start;
    sead::Vector3f target;
    calcRailStopApproach(mRailMover, RailStopMode::FollowBezierDirection, &target, &start);
    const RailMoveTarget move{mRailMover, &target};
    const auto front_dir = move.front_dir;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(move.getPosition(), "TargetPos", -1);
    params.addVec3(move.getPosition(), "DynTargetPos", -1);
    params.addVec3(start, "DynStartPos", -1);
    params.addVec3(front_dir, "FrontDir", -1);
    changeChild("停止点移動", &params);
}

void BezierRailMove::changeToMoveByRailType() {
    if (isRailBezier())
        changeToMove();
    else
        changeToMoveToStopPoint();
}

bool BezierRailMove::isRailBezier() const {
    return mRailMover.getRail() && mRailMover.getRail()->isBezier();
}

void BezierRailMove::changeToStop(f32 wait_frame) {
    sead::Vector3f target;
    calcRailStopPos(mRailMover, RailStopMode::FollowBezierDirection, &target);
    const RailMoveTarget move{mRailMover, &target};
    const auto front_dir = move.front_dir;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(move.getPosition(), "DynStopPos", -1);
    params.addFloat(wait_frame, "DynStopTime", -1);
    params.addVec3(move.getPosition(), "TargetPos", -1);
    params.addVec3(front_dir, "FrontDir", -1);
    changeChild("停止", &params);
}

ksys::map::Rail* BezierRailMove::getRail() {
    return mActor->getRail(0);
}

void BezierRailMove::advanceRailPos() {
    if (!mRailMover.hasRail())
        return;
    if (!mRailMover.isClosed() && mRailMover.isAtEnd() && shouldTurnBackAtRailEnd())
        mRailMover.setDirection(-mRailMover.getDirection());

    if (isRailBezier())
        mRailMover.advance(calcRailMoveSpeed() * ksys::VFR::instance()->getDeltaFrame());
    else
        mRailMover.advance(-1.0f);
}

f32 BezierRailMove::getRailPointProgress() const {
    return mRailMover.getProgress();
}

bool BezierRailMove::getNearestRailPos(f32* progress, sead::Vector3f* rail_pos,
                                       const sead::Vector3f& pos) const {
    const auto* rail = mRailMover.getRail();
    if (!rail)
        return false;

    const f32 nearest = rail->getNearestProgress(pos, 0.2f, -0.0f, false);
    if (progress)
        *progress = nearest;
    if (rail_pos)
        rail->calcTranslate(rail_pos, nearest);
    return true;
}

void BezierRailMove::startRailMove() {
    if (mRailMover.hasRail())
        changeToNextRailMove();
    else
        changeToStopAtCurrentPos();
}

void BezierRailMove::changeToStopAtCurrentPos() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "DynStopPos", -1);
    params.addFloat(9999.0f, "DynStopTime", -1);
    changeChild("停止", &params);
    setFailed();
}

void BezierRailMove::onReachRailPoint() {
    const f32 wait_frame = mRailMover.getRail()->getPointWaitFrame(s32(getRailPointProgress()));
    if (*mIsIgnoreNoWaitStopPoint_s && wait_frame <= 0.0f)
        changeToNextRailMove();
    else
        changeToStop(wait_frame);
}

bool BezierRailMove::shouldTurnBackAtRailEnd() {
    return true;
}

void BezierRailMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void BezierRailMove::loadParams_() {
    getStaticParam(&mIsIgnoreNoWaitStopPoint_s, "IsIgnoreNoWaitStopPoint");
}

}  // namespace uking::ai
