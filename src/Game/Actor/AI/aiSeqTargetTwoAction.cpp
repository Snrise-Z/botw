#include "Game/Actor/AI/aiSeqTargetTwoAction.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SeqTargetTwoAction::SeqTargetTwoAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void SeqTargetTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("先行動", &pack);
}

void SeqTargetTwoAction::loadParams_() {
    getStaticParam(&mIsFinishedByFailAction_s, "IsFinishedByFailAction");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void SeqTargetTwoAction::calc_() {
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed() && *mIsFinishedByFailAction_s) {
            setFailed();
            return;
        }

        if (isCurrentChild("先行動")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("後行動", &pack);
        } else {
            if (child->isFinished())
                setFinished();
            else
                setFailed();
            return;
        }
    }

    child->getDynamicParamImpl<sead::Vector3f>(
        mTargetPos_d, "TargetPos",
        &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f, ksys::AIDefParamType::Vec3>);
}

}  // namespace uking::ai
