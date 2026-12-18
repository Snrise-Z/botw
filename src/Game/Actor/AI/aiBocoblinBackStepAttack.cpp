#include "Game/Actor/AI/aiBocoblinBackStepAttack.h"

#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

BocoblinBackStepAttack::BocoblinBackStepAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BocoblinBackStepAttack::~BocoblinBackStepAttack() = default;

void BocoblinBackStepAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    // Sometimes the bokoblin attacks instead of only stepping back.
    const s32 roll = sead::GlobalRandom::instance()->getU32(100);
    if (roll < *mAttackPer_d) {
        const sead::Vector3f target_pos = *mTargetPos_d;
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("バックステップアタック", &pack);
    } else {
        const sead::Vector3f target_pos = *mTargetPos_d;
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("バックステップ", &pack);
    }
}

void BocoblinBackStepAttack::calc_() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");

    if (getCurrentChild()->isFinished()) {
        setFinished();
        return;
    }

    if (getCurrentChild()->isFailed())
        setFailed();
}

bool BocoblinBackStepAttack::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool BocoblinBackStepAttack::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    return getCurrentChild()->isFinished();
}

void BocoblinBackStepAttack::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAttackPer_d, "AttackPer");
}

}  // namespace uking::ai
