#include "Game/Actor/AI/aiTargetAttackAttitudeTgtSelect.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetAttackAttitudeTgtSelect::TargetAttackAttitudeTgtSelect(const InitArg& arg)
    : TargetAttackAttitudeTgt(arg) {}

TargetAttackAttitudeTgtSelect::~TargetAttackAttitudeTgtSelect() = default;

void TargetAttackAttitudeTgtSelect::calc_() {
    TargetAttackAttitudeTgt::calc_();
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void TargetAttackAttitudeTgtSelect::loadParams_() {
    TargetAttackAttitudeTgt::loadParams_();
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void TargetAttackAttitudeTgtSelect::changeToNormal(ksys::act::ai::InlineParamPack*) {
    TargetAttackAttitudeTgt::setEnemyAntiAttackFlagMaybe(false);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("通常", &pack);
}

void TargetAttackAttitudeTgtSelect::changeToAntiAttack(ksys::act::ai::InlineParamPack*) {
    TargetAttackAttitudeTgt::setEnemyAntiAttackFlagMaybe(true);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("対攻撃", &pack);
}

}  // namespace uking::ai
