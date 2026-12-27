#include "KingSystem/Sound/Actor/Action/actionStopAllDemoSoundAction.h"
#include "KingSystem/Sound/sndGroupControl.h"
#include "KingSystem/System/Timer.h"

namespace ksys::snd {

StopAllDemoSoundAction::StopAllDemoSoundAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

StopAllDemoSoundAction::~StopAllDemoSoundAction() = default;

bool StopAllDemoSoundAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void StopAllDemoSoundAction::enter_(ksys::act::ai::InlineParamPack*) {
    mStopTimer = 1.0f;
}

void StopAllDemoSoundAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void StopAllDemoSoundAction::loadParams_() {}

void StopAllDemoSoundAction::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mStopTimer <= 0.0f) {
        stopAllDemoSound();
        setFinished();
        mFlags.set(Flag::Changeable);
    }
    Timer::update(&mStopTimer, -1.0f);
}

}  // namespace ksys::snd
