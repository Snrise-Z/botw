#include "KingSystem/Sound/Actor/Action/actionSceneSoundCtrlAction.h"

#include "KingSystem/Sound/sndSceneSoundCtrl.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

SceneSoundCtrlAction::SceneSoundCtrlAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SceneSoundCtrlAction::~SceneSoundCtrlAction() = default;

bool SceneSoundCtrlAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SceneSoundCtrlAction::loadParams_() {
    getDynamicParam(&mBgmCtrlType_d, "BgmCtrlType");
    getDynamicParam(&mSeCtrlType_d, "SeCtrlType");
}

// NON_MATCHING: the original assigns each BGM control type constant in the entry block of the
// inlined string comparison loop, whereas our build materialises it in a shared successor block;
// this only changes instruction scheduling and the resulting value register assignment.
bool SceneSoundCtrlAction::oneShot_() {
    BgmCtrlType bgmCtrlType = BgmCtrlType::None;
    if (mBgmCtrlType_d == "Start")
        bgmCtrlType = BgmCtrlType::Start;
    else if (mBgmCtrlType_d == "StartWithFade")
        bgmCtrlType = BgmCtrlType::StartWithFade;
    else if (mBgmCtrlType_d == "Stop")
        bgmCtrlType = BgmCtrlType::Stop;
    else if (mBgmCtrlType_d == "StopWithFade")
        bgmCtrlType = BgmCtrlType::StopWithFade;
    else if (mBgmCtrlType_d == "Reduce")
        bgmCtrlType = BgmCtrlType::Reduce;
    else if (mBgmCtrlType_d == "ReduceOff")
        bgmCtrlType = BgmCtrlType::ReduceOff;
    else if (mBgmCtrlType_d == "Mute")
        bgmCtrlType = BgmCtrlType::Mute;
    else if (mBgmCtrlType_d == "MuteOff")
        bgmCtrlType = BgmCtrlType::MuteOff;

    SeCtrlType seCtrlType = SeCtrlType::None;
    if (mSeCtrlType_d == "EnvReduce")
        seCtrlType = SeCtrlType::EnvReduce;
    else if (mSeCtrlType_d == "EnvReduceOff")
        seCtrlType = SeCtrlType::EnvReduceOff;
    else if (mSeCtrlType_d == "WorldMute")
        seCtrlType = SeCtrlType::WorldMute;
    else if (mSeCtrlType_d == "WorldMuteOff")
        seCtrlType = SeCtrlType::WorldMuteOff;
    else if (mSeCtrlType_d == "TitleMute")
        seCtrlType = SeCtrlType::TitleMute;

    SoundMgr::instance()->mSceneSoundCtrl->setBgmSeCtrl(bgmCtrlType, seCtrlType);
    return true;
}

}  // namespace ksys::snd
