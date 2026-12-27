#include "Game/SystemPauseMgr.h"

#include <thread/seadThread.h>
#include <time/seadTickSpan.h>
#include "Game/Framework/frmCaptureGate.h"
#include "Game/Scene/gameScene.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::ui {
void clearHideMainLayerFlag();
}

namespace uking {

void gameSceneRequestPause();
bool gameSceneIsPauseReady();

SystemPauseMgr::SystemPauseMgr() = default;

SystemPauseMgr::~SystemPauseMgr() = default;

void SystemPauseMgr::pauseGameSceneAndWait() {
    gameSceneRequestPause();
    while (!gameSceneIsPauseReady())
        sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(10));
}

void SystemPauseMgr::waitForStageGenFinalStep() {
    gameSceneSetNeedStageGenFinalStepInPreCalc();
    while (!gameSceneIsNotNeedStageGenFinalStepInPreCalc())
        sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(10));
}

void SystemPauseMgr::clearHideMainLayerAndResumeEvents() {
    ui::clearHideMainLayerFlag();
    frm::CaptureGate::instance()->setEnabled(true);
    ksys::evt::Manager::instance()->resumeResidentEvents();
}

}  // namespace uking
