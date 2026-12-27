#include "Game/Actor/AI/aiKorokRailMove.h"

#include "Game/Actor/AI/aiRailMoveTarget.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

KorokRailMove::KorokRailMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KorokRailMove::~KorokRailMove() = default;

bool KorokRailMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void KorokRailMove::setupRailMove() {}

void KorokRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mRailMover.setRail(getRail(), 0.0f);
    mRailMover.setDirection(1);
    resetRailPos();
    mRailPointIdx = 0;
}

inline void KorokRailMove::changeToNextRailMove() {
    advanceRailPos();
    if (isRailBezier())
        changeToMove();
    else
        changeToMoveToStopPoint();
}

void KorokRailMove::calc_() {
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
            return;
        }
        if (isCurrentChild("移動")) {
            const s32 point = s32(mRailMover.getStartProgress());
            if (mRailPointIdx != point) {
                mRailPointIdx = point;
                onReachRailPoint();
            } else {
                changeToMove();
            }
            return;
        }
        if (isCurrentChild("停止点移動"))
            onReachRailPoint();
    } else if (child->isChangeable()) {
        if (isCurrentChild("移動")) {
            if (s32(mRailMover.getProgress()) != s32(mRailMover.getStartProgress()) &&
                getCurrentRailPointWaitFrame() > 0.0f) {
                changeToMoveToStopPoint();
            }
        } else {
            // As in BezierRailMove, a changeable stop alone does not advance the rail.
            isCurrentChild("停止");
        }
    }

    child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("レールに向かう")) {
        if (getCurrentChild()->isFinished())
            changeToNextRailMove();
        else
            setFailed();
    }
}

inline void KorokRailMove::addMoveSpeed(ksys::act::ai::InlineParamPack* params) const {
    params->addFloat(*mRailMoveSpeed_m, "Speed", -1);
    params->addFloat(*mRailMoveSpeed_m, "DynSpeed", -1);
}

inline void KorokRailMove::addRailType(ksys::act::ai::InlineParamPack* params) const {
    params->addBool(isRailBezier(), "IsBezier", -1);
    params->addBool(isRailBezier(), "DynIsBezier", -1);
}

// NON_MATCHING: Only the stack placement of the parameter pack and temporary key strings differs.
void KorokRailMove::changeToMove() {
    const RailMoveTarget move{mRailMover};
    ksys::act::ai::InlineParamPack params;
    params.addVec3(move.getPosition(), "TargetPos", -1);
    params.addVec3(move.getPosition(), "DynTargetPos", -1);
    addMoveSpeed(&params);
    addRailType(&params);
    changeChild("移動", &params);
}

f32 KorokRailMove::getCurrentRailPointWaitFrame() const {
    return mRailMover.getRail()->getPointWaitFrame(s32(mRailMover.getProgress()));
}

// NON_MATCHING: The stop target and all six parameters match; the temporary keys and parameter
// pack occupy different stack slots.
void KorokRailMove::changeToMoveToStopPoint() {
    sead::Vector3f target;
    calcRailStopApproach(mRailMover, RailStopMode::Truncate, &target);
    const RailMoveTarget move{mRailMover, &target};
    ksys::act::ai::InlineParamPack params;
    params.addVec3(move.getPosition(), "TargetPos", -1);
    params.addVec3(move.getPosition(), "DynTargetPos", -1);
    addMoveSpeed(&params);
    addRailType(&params);
    changeChild("停止点移動", &params);
}

bool KorokRailMove::isRailBezier() const {
    return mRailMover.getRail() && mRailMover.getRail()->isBezier();
}

void KorokRailMove::changeToStop(f32 wait_frame) {
    sead::Vector3f target;
    calcRailStopPos(mRailMover, RailStopMode::Truncate, &target);
    const RailMoveTarget move{mRailMover, &target};
    ksys::act::ai::InlineParamPack params;
    params.addVec3(move.getPosition(), "DynStopPos", -1);
    params.addFloat(wait_frame, "DynStopTime", -1);
    changeChild("停止", &params);
}

// NON_MATCHING: The parameter pack precedes the temporary key strings on the stack instead of
// following them. The child and all six parameters are unchanged.
void KorokRailMove::changeToGoToRail(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    params.addVec3(pos, "DynTargetPos", -1);
    addMoveSpeed(&params);
    addRailType(&params);
    changeChild("レールに向かう", &params);
}

ksys::map::Rail* KorokRailMove::getRail() {
    return mActor->getRail(0);
}

void KorokRailMove::advanceRailPos() {
    if (!mRailMover.hasRail())
        return;
    if (!mRailMover.isClosed() && mRailMover.isAtEnd() && shouldTurnBackAtRailEnd())
        mRailMover.setDirection(-mRailMover.getDirection());

    if (isRailBezier()) {
        const f32 speed = calcRailMoveSpeed();
        auto offset = sead::Vector3f::zero;
        auto pos = mRailMover.getCurrentPosition();
        calcOffsetFromPos(&offset, &pos);
        if (offset.length() < speed)
            mRailMover.advance(speed - offset.length());
    } else {
        mRailMover.advance(-1.0f);
    }
}

void KorokRailMove::calcOffsetFromPos(sead::Vector3f* offset, sead::Vector3f* pos) {
    offset->setSub(mActor->getMtx().getTranslation(), *pos);
}

// NON_MATCHING: The mover address is computed before the null check instead of in each branch,
// keeping the rail pointer in a separate saved register.
void KorokRailMove::resetRailPos() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f rail_pos;
    if (auto* rail = mRailMover.getRail()) {
        const f32 progress = rail->getNearestProgress(pos, 0.2f, -0.0f, false);
        rail->calcTranslate(&rail_pos, progress);
        mRailMover.setRail(getRail(), progress);
        mRailMover.setDirection(1);
    }

    if (!mRailMover.hasRail())
        changeToStopChild();
    else if ((rail_pos - pos).length() > *mOnRailDistance_s)
        changeToGoToRail(rail_pos);
    else
        changeToNextRailMove();
}

void KorokRailMove::changeToStopChild() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "DynStopPos", -1);
    params.addFloat(9999.0f, "DynStopTime", -1);
    changeChild("停止", &params);
    setFailed();
}

void KorokRailMove::onReachRailPoint() {
    const f32 wait_frame = getCurrentRailPointWaitFrame();
    if (*mIsIgnoreNoWaitStopPoint_s && wait_frame <= 0.0f)
        changeToNextRailMove();
    else
        changeToStop(wait_frame);
}

f32 KorokRailMove::calcRailMoveSpeed() {
    const auto pos = mRailMover.getPosition();
    const f32 distance = (mActor->getMtx().getTranslation() - pos).length();
    const f32 ratio = (distance - *mOnRailDistance_s) / (*mFarDistance_s - *mOnRailDistance_s);
    const f32 rate = sead::Mathf::clamp(ratio, 0.0f, 1.0f);
    const f32 speed = *mRailMoveSpeed_m;
    return (1.0f - rate) * speed;
}

bool KorokRailMove::shouldTurnBackAtRailEnd() {
    return true;
}

void KorokRailMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void KorokRailMove::loadParams_() {
    getStaticParam(&mOnRailDistance_s, "OnRailDistance");
    getStaticParam(&mFarDistance_s, "FarDistance");
    getStaticParam(&mIsIgnoreNoWaitStopPoint_s, "IsIgnoreNoWaitStopPoint");
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

}  // namespace uking::ai
