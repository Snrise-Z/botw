#include "Game/Actor/AI/behaviorConditionReset.h"
#include "Game/Actor/actCombatActor.h"

namespace uking::behavior {

ConditionReset::ConditionReset(const InitArg& arg) : Behavior(arg) {}

ConditionReset::~ConditionReset() = default;

bool ConditionReset::init_(sead::Heap*) {
    return true;
}

inline void ConditionReset::resetConditions() {
    auto* actor = sead::DynamicCast<act::CombatActor>(mActor);
    if (!actor)
        return;

    if (*mIsResetBurn_s)
        actor->clearElementState(2);
    if (*mIsResetIce_s)
        actor->clearElementState(1);
    if (*mIsResetElectric_s)
        actor->clearElementState(4);
}

void ConditionReset::enter() {
    resetConditions();
}

void ConditionReset::calc() {}

void ConditionReset::leave() {}

void ConditionReset::onChangeChild() {
    resetConditions();
}

void ConditionReset::loadParams() {
    getBool(&mIsResetBurn_s, "IsResetBurn");
    getBool(&mIsResetIce_s, "IsResetIce");
    getBool(&mIsResetElectric_s, "IsResetElectric");
}

}  // namespace uking::behavior
