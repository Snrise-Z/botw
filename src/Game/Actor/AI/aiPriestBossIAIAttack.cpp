#include "Game/Actor/AI/aiPriestBossIAIAttack.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

PriestBossIAIAttack::PriestBossIAIAttack(const InitArg& arg) : IAIAttack(arg) {}

PriestBossIAIAttack::~PriestBossIAIAttack() = default;

bool PriestBossIAIAttack::init_(sead::Heap* heap) {
    return IAIAttack::init_(heap);
}

void PriestBossIAIAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    IAIAttack::enter_(params);
}

void PriestBossIAIAttack::calc_() {
    auto* child = getCurrentChild();
    if (child && (child->isFinished() || child->isFailed()) && isCurrentChild("駆け寄り")) {
        sead::Vector3f pos;
        checkNavLineOfSightToLROffsetTargetPos(&pos);

        if (!isTargetWithinAttackRange(pos)) {
            if (uking::act::hasSteepContact(mActor, false)) {
                setFailed();
                return;
            }

            changeToSlashChild(pos);
            return;
        }
    }

    IAIAttack::calc_();
}

void PriestBossIAIAttack::leave_() {
    IAIAttack::leave_();
}

void PriestBossIAIAttack::loadParams_() {
    IAIAttack::loadParams_();
}

void PriestBossIAIAttack::changeToRunUp(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    pack.addVec3(pos, "MoveTargetPos", -1);
    changeChild("駆け寄り", &pack);
}

}  // namespace uking::ai
