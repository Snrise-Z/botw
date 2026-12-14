#include "Game/Actor/AI/aiSwitchWindHit.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

SwitchWindHit::SwitchWindHit(const InitArg& arg) : SwitchAI(arg) {}

SwitchWindHit::~SwitchWindHit() = default;

bool SwitchWindHit::init_(sead::Heap* heap) {
    return SwitchAI::init_(heap);
}

void SwitchWindHit::enter_(ksys::act::ai::InlineParamPack* params) {
    SwitchAI::enter_(params);
    mReceivedHitEndMessage = false;
    mWaitFinished = false;
    mIsWindHit = false;
    mWaitTimer = *mWaitTime_s;
}

void SwitchWindHit::calc_() {
    mWaitFinished = false;
    mIsWindHit = false;

    auto* actor = mActor;
    auto* wait_time = mWaitTime_s;
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    mWaitFinished = sead::Mathf::chase(&mWaitTimer, *wait_time, delta);

    if (auto* chemical = actor->getChemicalStuff())
        mIsWindHit = (chemical->mStateFlags >> 13) & 1;

    SwitchAI::calc_();
}

bool SwitchWindHit::shouldTurnOn() {
    if (!mIsWindHit || !mWaitFinished)
        return false;

    auto* actor = mActor;
    if (!actor->checkBasicSig())
        return false;
    return !actor->checkLinkBasicSig();
}

bool SwitchWindHit::shouldTurnOff() {
    if (!mIsWindHit || !mWaitFinished)
        return false;

    auto* actor = mActor;
    if (!actor->checkBasicSig())
        return true;
    return actor->checkLinkBasicSig();
}

bool SwitchWindHit::isTurnOnFinished() {
    auto* child = getCurrentChild();
    if (isCurrentChild("オン"))
        return child->isChangeable();
    return false;
}

bool SwitchWindHit::isTurnOffFinished() {
    auto* child = getCurrentChild();
    if (isCurrentChild("オフ") && child->isChangeable())
        return true;
    return mReceivedHitEndMessage;
}

bool SwitchWindHit::handleMessage_(const ksys::Message& message) {
    if (isCurrentChild("オフ待機"))
        return false;

    // 0x08000080: sent when the actor is no longer hit by wind.
    if (message.getType().value != 0x08000080)
        return false;

    mReceivedHitEndMessage = true;
    return true;
}

void SwitchWindHit::changeToOffWait() {
    mReceivedHitEndMessage = false;
    mWaitTimer = 0;
    changeChild("オフ待機");
}

void SwitchWindHit::changeToOnWait() {
    mWaitTimer = 0;
    changeChild("オン待機");
}

void SwitchWindHit::changeToOff() {
    changeChild("オフ");
}

void SwitchWindHit::changeToOn() {
    changeChild("オン");
}

void SwitchWindHit::leave_() {
    SwitchAI::leave_();
}

void SwitchWindHit::loadParams_() {
    SwitchAI::loadParams_();
    getStaticParam(&mWaitTime_s, "WaitTime");
}

}  // namespace uking::ai
