#include "KingSystem/Sound/Actor/Action/actionSceneSoundKillDuckingAction.h"

#include "KingSystem/Sound/sndDuckingMgr.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

SceneSoundKillDuckingAction::SceneSoundKillDuckingAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SceneSoundKillDuckingAction::~SceneSoundKillDuckingAction() = default;

bool SceneSoundKillDuckingAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SceneSoundKillDuckingAction::oneShot_() {
    SoundMgr::instance()->mDuckingMgr->stopDucking(mDuckerType_d, true);
    return true;
}

void SceneSoundKillDuckingAction::loadParams_() {
    getDynamicParam(&mDuckerType_d, "DuckerType");
}

}  // namespace ksys::snd
