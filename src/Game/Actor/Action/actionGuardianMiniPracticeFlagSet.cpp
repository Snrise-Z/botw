#include "Game/Actor/Action/actionGuardianMiniPracticeFlagSet.h"

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

GuardianMiniPracticeFlagSet::GuardianMiniPracticeFlagSet(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

GuardianMiniPracticeFlagSet::~GuardianMiniPracticeFlagSet() = default;

bool GuardianMiniPracticeFlagSet::init_(sead::Heap* heap) {
    // 4 = no practice has been observed yet.
    *mGuardianMiniPracticeState_a = 4;
    return true;
}

void GuardianMiniPracticeFlagSet::leave_() {
    switch (*mGuardianMiniPracticeState_a) {
    case 0:
        ksys::gdt::setFlag_ClearTutorial_SpinAttack(true, false);
        break;
    case 1:
        ksys::gdt::setFlag_ClearTutorial_GuardJust(true, false);
        break;
    case 2:
        ksys::gdt::setFlag_ClearTutorial_BackStep(true, false);
        break;
    case 3:
        ksys::gdt::setFlag_ClearTutorial_SideStep(true, false);
        break;
    default:
        break;
    }
}

void GuardianMiniPracticeFlagSet::loadParams_() {
    getAITreeVariable(&mGuardianMiniPracticeState_a, "GuardianMiniPracticeState");
}

void GuardianMiniPracticeFlagSet::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
