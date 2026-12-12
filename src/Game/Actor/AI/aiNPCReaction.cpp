#include "Game/Actor/AI/aiNPCReaction.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

NPCReaction::NPCReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NPCReaction::~NPCReaction() {
    ;
}

// NON_MATCHING: pure codegen difference. While building the temporary key string passed to
// changeChild, the compiler stores its two words with two separate stores instead of one paired
// store, making the function one instruction larger. The behaviour is identical.
void NPCReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mReactionId_d == 0) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mStaggerDir_d, "MoveDir", -1);
        changeChild("よろける", &pack);
    } else if (*mReactionId_d == 1) {
        ksys::act::ai::InlineParamPack pack;
        pack.addPointer(const_cast<char*>(mGazeASName_d.cstr()), "DynASName",
                        ksys::AIDefParamType::String, -1);
        changeChild("注視する", &pack);
    } else if (*mReactionId_d == 2) {
        ksys::act::ai::InlineParamPack pack;
        pack.addPointer(const_cast<char*>(mMessageId_d.cstr()), "MessageId",
                        ksys::AIDefParamType::String, -1);
        pack.addVec3(uking::act::getPlayerPosition(), "TargetPos", -1);
        changeChild("吹き出し", &pack);
    }
}

void NPCReaction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void NPCReaction::calc_() {
    if (isCurrentChild("よろける")) {
        if (getCurrentChild()->isFinished())
            setFinished();
    } else if (isCurrentChild("注視する")) {
        if (!*mIsReceiveInterest2_d)
            setFinished();
    } else if (isCurrentChild("吹き出し")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            setFinished();

        getCurrentChild()->getDynamicParamImpl<sead::Vector3f>(
            &uking::act::getPlayerPosition(), "TargetPos",
            &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f,
                                                         ksys::AIDefParamType::Vec3>);
    }
}

void NPCReaction::loadParams_() {
    getDynamicParam(&mReactionId_d, "ReactionId");
    getDynamicParam(&mIsReceiveInterest2_d, "IsReceiveInterest2");
    getDynamicParam(&mMessageId_d, "MessageId");
    getDynamicParam(&mGazeASName_d, "GazeASName");
    getDynamicParam(&mStaggerDir_d, "StaggerDir");
}

}  // namespace uking::ai
