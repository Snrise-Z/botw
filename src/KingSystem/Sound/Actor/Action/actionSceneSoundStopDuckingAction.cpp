#include "KingSystem/Sound/Actor/Action/actionSceneSoundStopDuckingAction.h"

#include "KingSystem/Sound/sndDuckingMgr.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

SceneSoundStopDuckingAction::SceneSoundStopDuckingAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SceneSoundStopDuckingAction::~SceneSoundStopDuckingAction() = default;

bool SceneSoundStopDuckingAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SceneSoundStopDuckingAction::oneShot_() {
    SoundMgr::instance()->mDuckingMgr->stopDucking(mDuckerType_d, false);
    return true;
}

void SceneSoundStopDuckingAction::loadParams_() {
    getDynamicParam(&mDuckerType_d, "DuckerType");
}

}  // namespace ksys::snd
