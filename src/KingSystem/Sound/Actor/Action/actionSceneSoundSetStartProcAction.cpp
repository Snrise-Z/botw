#include "KingSystem/Sound/Actor/Action/actionSceneSoundSetStartProcAction.h"

#include "KingSystem/Sound/sndSceneSoundCtrl.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

SceneSoundSetStartProcAction::SceneSoundSetStartProcAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SceneSoundSetStartProcAction::~SceneSoundSetStartProcAction() = default;

bool SceneSoundSetStartProcAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SceneSoundSetStartProcAction::oneShot_() {
    BgmCtrlType bgm = BgmCtrlType::Reduce;
    if (mBgmCtrlType_d == "Mute")
        bgm = BgmCtrlType::Mute;
    else if (mBgmCtrlType_d == "StopWithFade")
        bgm = BgmCtrlType::StopWithFade;
    else if (mBgmCtrlType_d == "StopWithShortFade")
        bgm = BgmCtrlType::StopWithShortFade;
    else if (mBgmCtrlType_d == "Stop")
        bgm = BgmCtrlType::Stop;
    else if (mBgmCtrlType_d == "None")
        bgm = BgmCtrlType::None;

    SeCtrlType se = SeCtrlType::EnvReduce;
    if (mSeCtrlType_d == "WorldMute")
        se = SeCtrlType::WorldMute;
    else if (mSeCtrlType_d == "None")
        se = SeCtrlType::None;

    auto* ctrl = SoundMgr::instance()->mSceneSoundCtrl;
    if (ctrl->isStartProcPending())
        ctrl->setStartProc(bgm, se);
    else
        ctrl->setBgmSeCtrl(bgm, se);
    return true;
}

void SceneSoundSetStartProcAction::loadParams_() {
    getDynamicParam(&mBgmCtrlType_d, "BgmCtrlType");
    getDynamicParam(&mSeCtrlType_d, "SeCtrlType");
}

}  // namespace ksys::snd
