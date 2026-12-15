#include "Game/Actor/Action/actionPunchAttack.h"

#include <prim/seadStringBuilder.h>

namespace uking::action {

PunchAttack::PunchAttack(const InitArg& arg) : ActionWithAS(arg) {}

PunchAttack::~PunchAttack() = default;

bool PunchAttack::init_(sead::Heap* heap) {
    return ActionWithAS::init_(heap);
}

void PunchAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionWithAS::enter_(params);
}

void PunchAttack::leave_() {
    ActionWithAS::leave_();
}

void PunchAttack::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mIsGuardPierce_s, "IsGuardPierce");
    getStaticParam(&mIsForceGuardBreak_s, "IsForceGuardBreak");
    getStaticParam(&mIsIniviciblePierce_s, "IsIniviciblePierce");
    getStaticParam(&mIsImpulseLarge_s, "IsImpulseLarge");
    getStaticParam(&mIsHeavy_s, "IsHeavy");
    getStaticParam(&mIsHammer_s, "IsHammer");
    getStaticParam(&mASName_s, "ASName");

    sead::FixedStringBuilder<64> name;
    name.format("AtkBodyName%d", 1);
    getStaticParam(&mAtkBodyName1_s, name);
    name.format("AtkBodyName%d", 2);
    getStaticParam(&mAtkBodyName2_s, name);
    name.format("AtkBodyName%d", 3);
    getStaticParam(&mAtkBodyName3_s, name);
}

void PunchAttack::calc_() {
    ActionWithAS::calc_();
}

}  // namespace uking::action
