#include "Game/Actor/AI/aiRemainsFireBattleStepSelector.h"

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::ai {

namespace {

/// Returns how many of the three attacks of the boss fight have already been performed.
s32 getNumAttacksDone(bool first, bool second, bool third) {
    s32 num = first ? 1 : 0;
    if (second)
        num = 2;
    if (third)
        num = 3;
    return num;
}

}  // namespace

RemainsFireBattleStepSelector::RemainsFireBattleStepSelector(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

RemainsFireBattleStepSelector::~RemainsFireBattleStepSelector() = default;

bool RemainsFireBattleStepSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RemainsFireBattleStepSelector::enter_(ksys::act::ai::InlineParamPack*) {
    const bool first = ksys::gdt::getFlag_Fire_Relic_Battle1stAttack(false);
    const bool second = ksys::gdt::getFlag_Fire_Relic_Battle2ndAttack(false);
    const bool third = ksys::gdt::getFlag_Fire_Relic_Battle3rdAttack(false);

    mPrevNumAttacksDone = mNumAttacksDone;
    mNumAttacksDone = getNumAttacksDone(first, second, third);

    switch (mNumAttacksDone) {
    case 0:
        changeChild("1st");
        break;
    case 1:
        changeChild("2nd");
        break;
    case 2:
        changeChild("3rd");
        break;
    default:
        changeChild("Idle");
        break;
    }
}

bool RemainsFireBattleStepSelector::reenter_(ksys::act::ai::ActionBase* other, bool x) {
    if (!ksys::act::ai::Ai::reenter_(other, true))
        return false;

    auto* other_selector =
        static_cast<RemainsFireBattleStepSelector*>(sead::DynamicCast<ksys::act::ai::Ai>(other));
    if (!other_selector)
        return false;

    mNumAttacksDone = other_selector->mNumAttacksDone;
    mPrevNumAttacksDone = other_selector->mPrevNumAttacksDone;
    return true;
}

void RemainsFireBattleStepSelector::calc_() {
    const bool first = ksys::gdt::getFlag_Fire_Relic_Battle1stAttack(false);
    const bool second = ksys::gdt::getFlag_Fire_Relic_Battle2ndAttack(false);
    const bool third = ksys::gdt::getFlag_Fire_Relic_Battle3rdAttack(false);

    const s32 prev_num_attacks_done = mNumAttacksDone;
    mPrevNumAttacksDone = prev_num_attacks_done;
    mNumAttacksDone = getNumAttacksDone(first, second, third);

    // Only switch to another attack stage when the number of performed attacks has changed.
    if (prev_num_attacks_done == mNumAttacksDone)
        return;

    switch (mNumAttacksDone) {
    case 0:
        changeChild("1st");
        break;
    case 1:
        changeChild("2nd");
        break;
    case 2:
        changeChild("3rd");
        break;
    default:
        changeChild("Idle");
        break;
    }
}

void RemainsFireBattleStepSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RemainsFireBattleStepSelector::loadParams_() {}

bool RemainsFireBattleStepSelector::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool RemainsFireBattleStepSelector::isFinished() const {
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
