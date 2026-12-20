#include "Game/Actor/AI/aiSwitchLinkTagCheck.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SwitchLinkTagCheck::SwitchLinkTagCheck(const InitArg& arg) : SwitchAI(arg) {}

SwitchLinkTagCheck::~SwitchLinkTagCheck() = default;

bool SwitchLinkTagCheck::init_(sead::Heap* heap) {
    return SwitchAI::init_(heap);
}

void SwitchLinkTagCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    SwitchAI::enter_(params);
}

void SwitchLinkTagCheck::calc_() {
    SwitchAI::calc_();
}

void SwitchLinkTagCheck::leave_() {
    SwitchAI::leave_();
}

void SwitchLinkTagCheck::loadParams_() {
    SwitchAI::loadParams_();
    getStaticParam(&mSignalType_s, "SignalType");
    getStaticParam(&mSetEnableJobTimerTiming_s, "SetEnableJobTimerTiming");
}

bool SwitchLinkTagCheck::isSignalOn() {
    return mActor->checkBasicSig();
}

bool SwitchLinkTagCheck::shouldTurnOn() {
    auto* actor = mActor;
    if (isCurrentChild("オフ待機") || isCurrentChild("オフ"))
        return actor->checkBasicSig();
    return false;
}

bool SwitchLinkTagCheck::shouldTurnOff() {
    auto* actor = mActor;
    if (isCurrentChild("オン待機") || isCurrentChild("オン"))
        return !actor->checkBasicSig();
    return false;
}

bool SwitchLinkTagCheck::isTurnOnFinished() {
    auto* child = getCurrentChild();
    if (isCurrentChild("オン"))
        return child->isFinished();
    return false;
}

bool SwitchLinkTagCheck::isTurnOffFinished() {
    auto* child = getCurrentChild();
    if (isCurrentChild("オフ"))
        return child->isFinished();
    return false;
}

}  // namespace uking::ai
