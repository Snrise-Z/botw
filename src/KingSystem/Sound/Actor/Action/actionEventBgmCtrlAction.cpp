#include "KingSystem/Sound/Actor/Action/actionEventBgmCtrlAction.h"

#include "KingSystem/Sound/sndEventBgmRemainsFireBattle.h"
#include "KingSystem/Sound/sndEventBgmRemainsWindBattle.h"

namespace ksys::snd {

EventBgmCtrlAction::EventBgmCtrlAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventBgmCtrlAction::~EventBgmCtrlAction() = default;

bool EventBgmCtrlAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventBgmCtrlAction::loadParams_() {
    getDynamicParam(&mCtrlType_d, "CtrlType");
}

bool EventBgmCtrlAction::oneShot_() {
    if (mCtrlType_d == "RemainsWindBattleBgm_Jump") {
        if (auto* bgm = getRemainsWindBattleBgmMaybe()) {
            bgm->jump();
            return true;
        }
    } else if (mCtrlType_d == "RemainsFireBattleBgm_Alert") {
        if (auto* bgm = getRemainsFireBattleBgmMaybe()) {
            bgm->alert(true);
            return true;
        }
    } else if (mCtrlType_d == "RemainsFireBattleBgm_Alert2") {
        if (auto* bgm = getRemainsFireBattleBgmMaybe()) {
            bgm->alert(false);
            return true;
        }
    }
    return false;
}

}  // namespace ksys::snd
