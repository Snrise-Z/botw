#include "KingSystem/Sound/Actor/Action/actionSceneSoundSetEndProcAction.h"

#include "KingSystem/Sound/sndSceneSoundCtrl.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

SceneSoundSetEndProcAction::SceneSoundSetEndProcAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SceneSoundSetEndProcAction::~SceneSoundSetEndProcAction() = default;

bool SceneSoundSetEndProcAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SceneSoundSetEndProcAction::oneShot_() {
    if (mCtrlType_d != "SkipAll")
        return false;

    SoundMgr::instance()->mSceneSoundCtrl->skipEndProc();
    return true;
}

void SceneSoundSetEndProcAction::loadParams_() {
    getDynamicParam(&mCtrlType_d, "CtrlType");
}

}  // namespace ksys::snd
