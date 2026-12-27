#include "KingSystem/Sound/Actor/Action/actionSceneSoundStartDuckingAction.h"

#include "KingSystem/Sound/sndDuckingMgr.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

SceneSoundStartDuckingAction::SceneSoundStartDuckingAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SceneSoundStartDuckingAction::~SceneSoundStartDuckingAction() = default;

bool SceneSoundStartDuckingAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SceneSoundStartDuckingAction::oneShot_() {
    SoundMgr::instance()->mDuckingMgr->startDucking(mDuckerType_d);
    return true;
}

void SceneSoundStartDuckingAction::loadParams_() {
    getDynamicParam(&mDuckerType_d, "DuckerType");
}

}  // namespace ksys::snd
