#include "Game/Actor/AI/aiGuardianMiniBeamAttack.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGuardianMini.h"

namespace uking::ai {

GuardianMiniBeamAttack::GuardianMiniBeamAttack(const InitArg& arg)
    : GuideBeamAttackEnemyBattle(arg) {}

GuardianMiniBeamAttack::~GuardianMiniBeamAttack() = default;

void GuardianMiniBeamAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    GuideBeamAttackEnemyBattle::enter_(params);
}

void GuardianMiniBeamAttack::leave_() {
    GuideBeamAttackEnemyBattle::leave_();
}

bool GuardianMiniBeamAttack::getAttackTargetPos(sead::Vector3f* pos) {
    if (!pos)
        return false;
    *pos = *getEnemyTargetPos(mActor);
    return true;
}

bool GuardianMiniBeamAttack::isNoAttackTimeOverMaybe() {
    if (*mAttackInterval_s < 0)
        return BreathAttackEnemyBattle::isNoAttackTimeOverMaybe();
    return mAttackTimer.value <= sead::Mathf::epsilon();
}

const sead::SafeString* GuardianMiniBeamAttack::getBreathName() {
    if (!mBreathName_s.isEmpty())
        return &mBreathName_s;

    const auto* params = mActor->getParam()->getRes().mGParamList;
    const auto* mini = params ? params->getGuardianMini() : nullptr;
    if (mini) {
        if (*mIsFinalBattle_s)
            return &mini->mFinalBeamName.ref();
        return &mini->mBeamName.ref();
    }
    return &sead::SafeString::cEmptyString;
}

void GuardianMiniBeamAttack::loadParams_() {
    GuideBeamAttackEnemyBattle::loadParams_();
    getStaticParam(&mHeadNodeName_s, "HeadNodeName");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mEndShaderASFrame_s, "EndShaderASFrame");
    getStaticParam(&mLoopShaderASName_s, "LoopShaderASName");
    getStaticParam(&mEndShaderASName_s, "EndShaderASName");
    getStaticParam(&mPreLaunchEffectName_s, "PreLaunchEffectName");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsFinalBattle_s, "IsFinalBattle");
    getStaticParam(&mInDirAngle_s, "InDirAngle");
}

}  // namespace uking::ai
