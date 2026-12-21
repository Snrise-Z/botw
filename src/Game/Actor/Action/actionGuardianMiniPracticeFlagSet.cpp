#include "Game/Actor/Action/actionGuardianMiniPracticeFlagSet.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Sound/sndTutorialDungeonBgmGroup.h"

namespace uking::action {

GuardianMiniPracticeFlagSet::GuardianMiniPracticeFlagSet(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

GuardianMiniPracticeFlagSet::~GuardianMiniPracticeFlagSet() = default;

bool GuardianMiniPracticeFlagSet::init_(sead::Heap* heap) {
    *mGuardianMiniPracticeState_a = 4;
    return true;
}

void GuardianMiniPracticeFlagSet::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);

    auto* damage_mgr = getActor()->getDamageMgr();
    if (!damage_mgr)
        return;
    if (static_cast<s32>(damage_mgr->getDamage()) < 1)
        return;

    --*mGuardianMiniPracticeState_a;

    auto* bgm = ksys::snd::getTutorialDungeonBgmGroup();
    if (!bgm)
        return;

    switch (*mGuardianMiniPracticeState_a) {
    case 3:
        bgm->setState1();
        return;
    case 2:
        bgm->setState2();
        return;
    case 1:
        bgm->setState3();
        return;
    }
}

void GuardianMiniPracticeFlagSet::leave_() {
    switch (*mGuardianMiniPracticeState_a) {
    case 0:
        ksys::gdt::setFlag_ClearTutorial_SpinAttack(true, false);
        return;
    case 1:
        ksys::gdt::setFlag_ClearTutorial_GuardJust(true, false);
        return;
    case 2:
        ksys::gdt::setFlag_ClearTutorial_BackStep(true, false);
        return;
    case 3:
        ksys::gdt::setFlag_ClearTutorial_SideStep(true, false);
        return;
    default:
        return;
    }
}

void GuardianMiniPracticeFlagSet::loadParams_() {
    getAITreeVariable(&mGuardianMiniPracticeState_a, "GuardianMiniPracticeState");
}

void GuardianMiniPracticeFlagSet::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
