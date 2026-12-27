#include "KingSystem/Sound/Actor/Action/actionCustomDuckingEndAction.h"

#include "KingSystem/Sound/sndSceneSoundCtrl.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

CustomDuckingEndAction::CustomDuckingEndAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

CustomDuckingEndAction::~CustomDuckingEndAction() = default;

bool CustomDuckingEndAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool CustomDuckingEndAction::oneShot_() {
    SoundMgr::instance()->mSceneSoundCtrl->endCustomDucking();
    return true;
}

void CustomDuckingEndAction::loadParams_() {}

}  // namespace ksys::snd
