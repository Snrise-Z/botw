#include "Game/Actor/AI/aiHeightSelectTwoAction.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HeightSelectTwoAction::HeightSelectTwoAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HeightSelectTwoAction::~HeightSelectTwoAction() = default;

bool HeightSelectTwoAction::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool HeightSelectTwoAction::isFinished() const {
    return getCurrentChild()->isFinished();
}

// NON_MATCHING: pure codegen difference. The body is written inline because this compiler would
// otherwise emit changeToInOrOutOfRangeChild() as a tail call here instead of inlining it as the
// original does. The timer reset's two float stores are scheduled in the opposite order, and the
// height range branch selects the child with the "less-or-equal" condition code instead of the
// original "greater-than" (identical except for NaN).
void HeightSelectTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(static_cast<f32>(*mSelectCheckInterval_s));

    if (mActor == nullptr || mTargetPos_d->y - mActor->getMtx().m[1][3] < *mHeightMin_s ||
        mTargetPos_d->y - mActor->getMtx().m[1][3] > *mHeightMax_s) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("レンジ外", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("レンジ内", &pack);
    }
}

void HeightSelectTwoAction::calc_() {
    if (getCurrentChild()->isFinished()) {
        setFinished();
        return;
    }

    if (getCurrentChild()->isFailed()) {
        setFailed();
        return;
    }

    getCurrentChild()->getDynamicParamImpl<sead::Vector3f>(
        mTargetPos_d, "TargetPos",
        &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f, ksys::AIDefParamType::Vec3>);

    if (!(mTimer.value <= sead::Mathf::epsilon()))
        mTimer.update();

    if (getCurrentChild()->isChangeable() && *mSelectCheckInterval_s >= 0 &&
        mTimer.value <= sead::Mathf::epsilon()) {
        changeToInOrOutOfRangeChild();
    }
}

// NON_MATCHING: pure codegen difference. The compiler lays the "out of range" child block out
// as the fall-through and so encodes the height comparison with the opposite branch sense
// (identical except for NaN).
void HeightSelectTwoAction::changeToInOrOutOfRangeChild() {
    if (mActor == nullptr || mTargetPos_d->y - mActor->getMtx().m[1][3] < *mHeightMin_s ||
        mTargetPos_d->y - mActor->getMtx().m[1][3] > *mHeightMax_s) {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("レンジ外", &params);
    } else {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("レンジ内", &params);
    }
}

void HeightSelectTwoAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HeightSelectTwoAction::loadParams_() {
    getStaticParam(&mSelectCheckInterval_s, "SelectCheckInterval");
    getStaticParam(&mHeightMin_s, "HeightMin");
    getStaticParam(&mHeightMax_s, "HeightMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
