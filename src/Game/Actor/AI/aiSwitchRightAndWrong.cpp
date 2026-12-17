#include "Game/Actor/AI/aiSwitchRightAndWrong.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

SwitchRightAndWrong::SwitchRightAndWrong(const InitArg& arg) : SwitchAI(arg) {}

SwitchRightAndWrong::~SwitchRightAndWrong() = default;

bool SwitchRightAndWrong::init_(sead::Heap* heap) {
    return SwitchAI::init_(heap);
}

void SwitchRightAndWrong::enter_(ksys::act::ai::InlineParamPack* params) {
    SwitchAI::enter_(params);
    mWaitFinished = false;
    mReceivedOnMessage = false;
    mReceivedOffMessage = false;
    mIsFirstOn = true;
    mTimer = *mWaitTime_s;
    mActor->emitBasicSigOn();
}

void SwitchRightAndWrong::calc_() {
    mWaitFinished = false;

    auto* wait_time = mWaitTime_s;
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    mWaitFinished = sead::Mathf::chase(&mTimer, *wait_time, delta);

    SwitchAI::calc_();
}

void SwitchRightAndWrong::leave_() {
    SwitchAI::leave_();
}

void SwitchRightAndWrong::loadParams_() {
    SwitchAI::loadParams_();
    getStaticParam(&mWaitTime_s, "WaitTime");
}

bool SwitchRightAndWrong::isSignalOn() {
    auto* actor = mActor;
    if (!actor->checkBasicSig())
        return false;
    return actor->checkLinkBasicSig();
}

bool SwitchRightAndWrong::shouldTurnOnFirstTimeMaybe() {
    return mIsFirstOn && mWaitFinished && mReceivedOnMessage;
}

bool SwitchRightAndWrong::shouldTurnOn() {
    return !mIsFirstOn && mWaitFinished && mReceivedOnMessage;
}

bool SwitchRightAndWrong::shouldTurnOff() {
    return mWaitFinished && mReceivedOffMessage;
}

// NON_MATCHING: the original materialises the boolean value of the "オン || 初回オン" check into a
// register even though it is never read afterwards, while our compiler branches on the check
// directly. No other difference.
bool SwitchRightAndWrong::isTurnOnFinished() {
    auto* child = getCurrentChild();
    const bool turning_on = isCurrentChild("オン") || isCurrentChild("初回オン");
    if (!turning_on)
        return false;
    return child->isFinished();
}

bool SwitchRightAndWrong::isTurnOffFinished() {
    auto* child = getCurrentChild();
    if (isCurrentChild("オフ"))
        return child->isFinished();
    return false;
}

void SwitchRightAndWrong::onNoStateChange() {
    if (shouldTurnOnFirstTimeMaybe())
        changeToFirstOn();
}

bool SwitchRightAndWrong::handleMessage_(const ksys::Message& message) {
    // 0x0800007f: sent when the puzzle is solved correctly; request a transition to オン.
    if (message.getType().value == 0x0800007f)
        mReceivedOnMessage = true;

    // 0x08000080: sent when the puzzle is solved incorrectly; request a transition to オフ.
    if (message.getType().value == 0x08000080) {
        if (!isCurrentChild("オフ待機")) {
            mReceivedOffMessage = true;
            return true;
        }
    }

    return false;
}

void SwitchRightAndWrong::changeToOffWait() {
    mReceivedOffMessage = false;
    mIsFirstOn = true;
    mTimer = 0;
    changeChild("オフ待機");
}

void SwitchRightAndWrong::changeToOnWait() {
    mReceivedOnMessage = false;
    mTimer = 0;
    changeChild("オン待機");
}

void SwitchRightAndWrong::changeToOff() {
    mReceivedOffMessage = false;
    changeChild("オフ");
}

void SwitchRightAndWrong::changeToOn() {
    mReceivedOnMessage = false;
    changeChild("オン");
}

void SwitchRightAndWrong::changeToFirstOn() {
    mReceivedOnMessage = false;
    mIsFirstOn = false;
    changeChild("初回オン");
}

}  // namespace uking::ai
