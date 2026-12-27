#include "KingSystem/Sound/Actor/Action/actionCustomDuckingStartAction.h"

#include "KingSystem/Sound/sndSceneSoundCtrl.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

CustomDuckingStartAction::CustomDuckingStartAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

CustomDuckingStartAction::~CustomDuckingStartAction() = default;

bool CustomDuckingStartAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool CustomDuckingStartAction::oneShot_() {
    SceneSoundCtrl::CustomDuckingArg arg;
    arg.target_groups = mTargetGroups_d;
    arg.except_groups = mExceptGroups_d;
    arg.volume = *mVolume_d;
    arg.fade_out_sec = *mFadeOutSec_d;
    arg.fade_in_sec = *mFadeInSec_d;
    arg.start_delay_sec = *mStartDelaySec_d;
    SoundMgr::instance()->mSceneSoundCtrl->startCustomDucking(arg);
    return true;
}

void CustomDuckingStartAction::loadParams_() {
    getDynamicParam(&mVolume_d, "Volume");
    getDynamicParam(&mFadeOutSec_d, "FadeOutSec");
    getDynamicParam(&mFadeInSec_d, "FadeInSec");
    getDynamicParam(&mStartDelaySec_d, "StartDelaySec");
    getDynamicParam(&mTargetGroups_d, "TargetGroups");
    getDynamicParam(&mExceptGroups_d, "ExceptGroups");
}

}  // namespace ksys::snd
