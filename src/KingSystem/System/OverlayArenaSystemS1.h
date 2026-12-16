#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys {

// FIXME: incomplete
// ksys-side counterpart of ISystemPauseMgr: same interface and virtual function order,
// but only the resource/thread side of the pause sequence is carried out here. The
// UI-layer operations that have nothing to do on this side are stubbed out.
class OverlayArenaSystemS1 final {
public:
    OverlayArenaSystemS1();
    virtual ~OverlayArenaSystemS1();

    virtual void init();
    virtual void waitForOnUiActorMgrAndBlockSaveMaybe();
    virtual void stopNfpAndWaitForSaveMgr();
    virtual void waitForOnUiActorMgr();
    virtual void pauseGameSceneAndWait();
    virtual bool releaseScreensAndShowMainLayer();
    virtual void onSystemPauseResume();
    virtual void waitForStageGenFinalStep();
    virtual void restoreMainLayerAndResumeGameScene();
    virtual bool hideMainLayer();
    virtual void openFadeScreen();
    virtual void showMainLayerAndResumeProcJobs();
    virtual void clearHideMainLayerAndResumeEvents();
};
KSYS_CHECK_SIZE_NX150(OverlayArenaSystemS1, 0x8);

}  // namespace ksys
