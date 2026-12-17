#include "Game/Actor/AI/aiTurnPreAction.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TurnPreAction::TurnPreAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TurnPreAction::~TurnPreAction() = default;

void TurnPreAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (uking::act::isPosInMtxFrontConeHorizontal(*mTargetPos_d, mActor->getMtx(),
                                                  *mTurnStartAngle_s)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("行動", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("ターン", &pack);
    }
}

void TurnPreAction::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ターン")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("行動", &pack);
            return;
        }
    }

    child = getCurrentChild();
    const bool isAction = (child->isFinished() || child->isFailed()) && isCurrentChild("行動");

    child = getCurrentChild();
    if (isAction) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
    } else {
        child->setDynamicParam(*mTargetPos_d, "TargetPos");
    }
}

void TurnPreAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TurnPreAction::loadParams_() {
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
