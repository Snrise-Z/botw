#include "KingSystem/Sound/Actor/Action/actionSceneSoundNotifyTalkAction.h"

#include "KingSystem/Sound/sndExpressionSoundCtrl.h"

namespace ksys::snd {

SceneSoundNotifyTalkAction::SceneSoundNotifyTalkAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SceneSoundNotifyTalkAction::~SceneSoundNotifyTalkAction() = default;

bool SceneSoundNotifyTalkAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SceneSoundNotifyTalkAction::oneShot_() {
    if (mCtrlType_d == "BeginTalk")
        ExpressionSoundCtrl::instance()->notifyBeginTalk();
    else if (mCtrlType_d == "EndTalk")
        ExpressionSoundCtrl::instance()->notifyEndTalk();
    else if (mCtrlType_d == "SkipNotify")
        ExpressionSoundCtrl::instance()->setSkipTalkNotification(true);
    else
        return false;

    return true;
}

void SceneSoundNotifyTalkAction::loadParams_() {
    getDynamicParam(&mCtrlType_d, "CtrlType");
}

}  // namespace ksys::snd
