#include "Game/Actor/AI/aiGuardianMiniBeamToExplosives.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GuardianMiniBeamToExplosives::GuardianMiniBeamToExplosives(const InitArg& arg)
    : GuardianMiniBeamAttack(arg) {}

GuardianMiniBeamToExplosives::~GuardianMiniBeamToExplosives() = default;

void GuardianMiniBeamToExplosives::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!isTargetInExplosivesAvoidDist()) {
        GuardianMiniBeamAttack::enter_(params);
        return;
    }

    sead::Vector3f target_pos;
    getAttackTargetPos(&target_pos);

    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(target_pos, "TargetPos", -1);
    changeChild("後ずさり", &child_params);
}

// NON_MATCHING: codegen only - the actor pointer is loaded before the target position is copied
// into the temporary passed to setBoneControlLookAtPosWithOffset, instead of after; the compiled
// instruction sequence is otherwise identical.
void GuardianMiniBeamToExplosives::calc_() {
    auto* child = getCurrentChild();
    if (child->isChangeable() &&
        isCatchTargetUncatchable(mTargetActor_d, 999.0f, 999.0f, sead::Mathf::pi(), mActor)) {
        setFailed();
        return;
    }

    if (isCurrentChild("後ずさり")) {
        child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            setRandomAttackInterval();
            changeToBattlePrepare();
            return;
        }

        sead::Vector3f target_pos;
        getAttackTargetPos(&target_pos);
        setBoneControlLookAtPosWithOffset(mActor, sead::Vector3f{target_pos});
        getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
        return;
    }

    GuardianMiniBeamAttack::calc_();
    if (isCurrentChild("戦闘攻撃")) {
        sead::Vector3f target_pos;
        if (getAttackTargetPos(&target_pos)) {
            setBoneControlLookAtPosWithOffset(mActor, target_pos);
            getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
        }
    }
}

bool GuardianMiniBeamToExplosives::getAttackTargetPos(sead::Vector3f* pos) {
    if (!pos)
        return false;

    if (!mTargetActor_d)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    accessor.getActorMtx().getTranslation(*pos);
    return true;
}

bool GuardianMiniBeamToExplosives::canStartAttack() {
    return isTargetInAttackAngle();
}

void GuardianMiniBeamToExplosives::createBreathActor() {}

void GuardianMiniBeamToExplosives::loadParams_() {
    GuardianMiniBeamAttack::loadParams_();
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
