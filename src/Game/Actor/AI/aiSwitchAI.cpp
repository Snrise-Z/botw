#include "Game/Actor/AI/aiSwitchAI.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SwitchAI::SwitchAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwitchAI::~SwitchAI() = default;

bool SwitchAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SwitchAI::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isSignalOn())
        changeToOnWait();
    else
        changeToOffWait();
}

void SwitchAI::calc_() {
    getCurrentChild();
    if (shouldTurnOn())
        changeToOn();
    else if (shouldTurnOff())
        changeToOff();
    else if (isTurnOffFinished())
        changeToOffWait();
    else if (isTurnOnFinished())
        changeToOnWait();
    else
        onNoStateChange();
}

void SwitchAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SwitchAI::loadParams_() {}

bool SwitchAI::isSignalOn() {
    return mActor->checkLinkBasicSig();
}

bool SwitchAI::shouldTurnOn() {
    return false;
}

bool SwitchAI::shouldTurnOff() {
    return false;
}

bool SwitchAI::isTurnOnFinished() {
    return false;
}

bool SwitchAI::isTurnOffFinished() {
    return false;
}

void SwitchAI::onNoStateChange() {}

void SwitchAI::changeToOffWait() {
    changeChild("オフ待機");
}

void SwitchAI::changeToOnWait() {
    changeChild("オン待機");
}

void SwitchAI::changeToOff() {
    changeChild("オフ");
}

void SwitchAI::changeToOn() {
    changeChild("オン");
}

}  // namespace uking::ai
