#include "Game/Actor/AI/aiNPCAttentionAI.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Resource/Actor/resResourceAwareness.h"

namespace uking::ai {

NPCAttentionAI::NPCAttentionAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NPCAttentionAI::~NPCAttentionAI() = default;

bool NPCAttentionAI::init_(sead::Heap* heap) {
    if (*mIsUseSight_s)
        mAngle = mActor->getParam()->getRes().mAwareness->sight_angle.ref();
    else
        mAngle = *mTurnAngleDiff_s;

    return true;
}

void NPCAttentionAI::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(*mDurationTime_s * 30);

    if (uking::act::isPosInMtxFrontConeHorizontal(*mTargetPos_d, mActor->getMtx(), mAngle))
        changeToAttention();
    else
        changeToTurnToFace();
}

void NPCAttentionAI::changeToTurnToFace() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addVec3(sead::Vector3f::zero, "TargetRot", -1);
    changeChild("振り向く", &pack);
}

void NPCAttentionAI::calc_() {
    if (isCurrentChild("振り向く")) {
        if (getCurrentChild()->isFinished())
            changeToAttention();
    } else if (isCurrentChild("注目")) {
        if (!uking::act::isPosInMtxFrontConeHorizontal(*mTargetPos_d, mActor->getMtx(), mAngle))
            changeToTurnToFace();
    }

    if (*mDurationTime_s != -1) {
        if (mTimer.value <= sead::Mathf::epsilon())
            setFinished();
        else
            mTimer.update();
    }
}

void NPCAttentionAI::changeToAttention() {
    changeChild("注目");
}

void NPCAttentionAI::loadParams_() {
    getStaticParam(&mDurationTime_s, "DurationTime");
    getStaticParam(&mTurnAngleDiff_s, "TurnAngleDiff");
    getStaticParam(&mIsUseSight_s, "IsUseSight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
