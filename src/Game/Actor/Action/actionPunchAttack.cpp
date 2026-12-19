#include "Game/Actor/Action/actionPunchAttack.h"

#include <prim/seadStringBuilder.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

PunchAttack::PunchAttack(const InitArg& arg) : ActionWithAS(arg) {}

PunchAttack::~PunchAttack() = default;

bool PunchAttack::init_(sead::Heap* heap) {
    return ActionWithAS::init_(heap);
}

void PunchAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionWithAS::enter_(params);
    uking::ai::addDamageCallback(mActor, 4, &mDamageCallback);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

// NON_MATCHING: the original probes the null character before loading the first attack body
// name's string pointer, this build does it the other way round, so the two loads in the entry
// block are ordered differently; the values, the calls and the control flow are identical.
void PunchAttack::leave_() {
    ksys::act::Actor* actor = mActor;
    if (!mAtkBodyName1_s.isEmpty()) {
        uking::act::removeAtkBodyFromWorldByName(actor, mAtkBodyName1_s);
        if (!mAtkBodyName2_s.isEmpty()) {
            uking::act::removeAtkBodyFromWorldByName(actor, mAtkBodyName2_s);
            if (!mAtkBodyName3_s.isEmpty())
                uking::act::removeAtkBodyFromWorldByName(actor, mAtkBodyName3_s);
        }
    }

    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);
    StopBase::leave_();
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

// NON_MATCHING: the temporary safe string occupies a stack slot eight bytes higher in the
// original (its frame carries more padding) and the original probes the null character before
// loading the first attack body name's string pointer; the values, the calls and the control flow
// are identical.
void PunchAttack::calc_() {
    ActionWithAS::calc_();

    sead::SafeString as_name;
    if (uking::ai::checkASAttackEventStart(mActor, &as_name, 0, 0)) {
        activateAttackSensorFromParams(this, as_name);
    } else if (uking::ai::checkASAttackEventEnd(mActor, nullptr, 0, 0)) {
        ksys::act::Actor* actor = mActor;
        if (!mAtkBodyName1_s.isEmpty()) {
            uking::act::removeAtkBodyFromWorldByName(actor, mAtkBodyName1_s);
            if (!mAtkBodyName2_s.isEmpty()) {
                uking::act::removeAtkBodyFromWorldByName(actor, mAtkBodyName2_s);
                if (!mAtkBodyName3_s.isEmpty())
                    uking::act::removeAtkBodyFromWorldByName(actor, mAtkBodyName3_s);
            }
        }
    }
}

}  // namespace uking::action
