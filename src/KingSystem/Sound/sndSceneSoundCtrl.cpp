#include "KingSystem/Sound/sndSceneSoundCtrl.h"

#include "KingSystem/Sound/sndBgmMgr.h"
#include "KingSystem/Sound/sndDuckingMgr.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

SceneSoundCtrl::SceneSoundCtrl(sead::Heap* heap) : mSceneBgmEmitter(heap) {}

SceneSoundCtrl::~SceneSoundCtrl() = default;

void SceneSoundCtrl::setBgmSeCtrl(BgmCtrlType bgm, SeCtrlType se) {
    const auto start = [](BgmFadeType fade_type) {
        SoundMgr::instance()->mBgmMgr->start(fade_type);
        SoundMgr::instance()->mBgmMgr->startEntries(fade_type);
    };
    const auto stop = [](BgmFadeType fade_type) {
        SoundMgr::instance()->mBgmMgr->stop(fade_type);
        SoundMgr::instance()->mBgmMgr->stopEntries(fade_type);
    };

    switch (bgm) {
    case BgmCtrlType::Start:
        start(BgmFadeType::NoFade);
        break;
    case BgmCtrlType::StartWithFade:
        start(BgmFadeType::Normal);
        break;
    case BgmCtrlType::Stop:
        stop(BgmFadeType::NoFade);
        break;
    case BgmCtrlType::StopWithFade:
        stop(BgmFadeType::Normal);
        break;
    case BgmCtrlType::StopWithShortFade:
        stop(BgmFadeType::Short);
        break;
    case BgmCtrlType::Reduce:
        SoundMgr::instance()->mDuckingMgr->startDucking(DuckerType::cEvtBgmReduce);
        break;
    case BgmCtrlType::ReduceOff:
        SoundMgr::instance()->mDuckingMgr->stopDucking(DuckerType::cEvtBgmReduce, false);
        break;
    case BgmCtrlType::Mute:
        SoundMgr::instance()->mDuckingMgr->startDucking(DuckerType::cEvtBgmMute);
        break;
    case BgmCtrlType::MuteOff:
        SoundMgr::instance()->mDuckingMgr->stopDucking(DuckerType::cEvtBgmMute, false);
        break;
    }

    switch (se) {
    case SeCtrlType::WorldMute:
        SoundMgr::instance()->mDuckingMgr->startDucking(DuckerType::cEvtWorldMute);
        break;
    case SeCtrlType::WorldMuteOff:
        SoundMgr::instance()->mDuckingMgr->stopDucking(DuckerType::cEvtWorldMute, false);
        break;
    case SeCtrlType::EnvReduce:
        SoundMgr::instance()->mDuckingMgr->startDucking(DuckerType::cEvtEnvReduce);
        break;
    case SeCtrlType::EnvReduceOff:
        SoundMgr::instance()->mDuckingMgr->stopDucking(DuckerType::cEvtEnvReduce, false);
        break;
    case SeCtrlType::TitleMute:
        SoundMgr::instance()->mDuckingMgr->startDucking(DuckerType::cTitleMute);
        break;
    }
}

void SceneSoundCtrl::setStartProc(BgmCtrlType bgm, SeCtrlType se) {
    mStartBgmCtrl = bgm;
    mStartSeCtrl = se;
}

void SceneSoundCtrl::endCustomDucking() {
    SoundMgr::instance()->mDuckingMgr->stopDucking(DuckerType::cCustomEvt, false);
    SoundMgr::instance()->mDuckingMgr->stopDucking(DuckerType::cCustomEvt2, false);
}

}  // namespace ksys::snd
