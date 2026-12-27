#include "KingSystem/Sound/Actor/Action/actionBattleDungeonBGMAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndTestOfStrengthBgmGroup.h"

namespace ksys::snd {

BattleDungeonBGMAction::BattleDungeonBGMAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BattleDungeonBGMAction::~BattleDungeonBGMAction() = default;

bool BattleDungeonBGMAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BattleDungeonBGMAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void BattleDungeonBGMAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void BattleDungeonBGMAction::loadParams_() {}

void BattleDungeonBGMAction::calc_() {
    const bool use_reward = getActor()->checkBasicSig();
    auto* group = getTestOfStrengthBgmGroup();
    if (use_reward) {
        if (group)
            group->setUseRewardBgm(true);
    } else {
        if (group)
            group->setUseRewardBgm(false);
    }
}

}  // namespace ksys::snd
