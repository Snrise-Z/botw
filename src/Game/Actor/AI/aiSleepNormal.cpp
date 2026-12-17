#include "Game/Actor/AI/aiSleepNormal.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

SleepNormal::SleepNormal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SleepNormal::~SleepNormal() = default;

bool SleepNormal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SleepNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    mAwakeTimer.reset(*mAwakeDelayTime_s);
    mHasNoticeTarget = false;

    if (auto* awareness = mActor->getAwareness()) {
        mWasAnySensorEnabled = awareness->hasAnySensorEnabled();
        mWasSightSensorEnabled = awareness->mSightSensor && awareness->mSightSensor->isEnabled();
        awareness->enable();
    }

    if (mActor->getRootAi()->getI() == 5) {
        changeChild("横になる", nullptr);
        return;
    }

    if (auto* awareness = mActor->getAwareness()) {
        awareness->disableSensor(0);
        awareness->disableSensor(2);
        if (!*mIsAwakenByHearing_s)
            awareness->disableSensor(1);
    }
    changeChild("睡眠", nullptr);
}

void SleepNormal::leave_() {
    if (isActorDeletedOrDeleting())
        return;

    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return;

    if (mWasAnySensorEnabled) {
        awareness->enableSensor(0);
        return;
    }

    awareness->setSensorScale(1.0f);
    awareness->disable();
}

// NON_MATCHING: the original materialises the result of the current-child test into a dead boolean
// local, which also enlarges the stack frame by one temporary-sized slot; this build branches on
// the call results directly. Every call and branch is identical.
bool SleepNormal::isChangeable() const {
    if (isCurrentChild("起き上がる")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            return true;
    }

    if (!isCurrentChild("待機") && !isCurrentChild("横になる"))
        return false;
    return getCurrentChild()->isChangeable();
}

void SleepNormal::changeToWakeUp() {
    changeChild("起き上がる", nullptr);
}

void SleepNormal::changeToWait() {
    if (mWasSightSensorEnabled) {
        if (auto* awareness = mActor->getAwareness())
            awareness->enableSensor(0);
    }

    sead::Vector3f target_pos;
    if (getNoticeTargetPos(&target_pos)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("待機", &pack);
    } else {
        changeChild("待機", nullptr);
    }
}

bool SleepNormal::shouldWakeUp() {
    return false;
}

void SleepNormal::setNoticeTarget(s32 sensor, ksys::act::AwarenessSource* source) {}

bool SleepNormal::getNoticeTargetPos(sead::Vector3f* out) {
    return false;
}

void SleepNormal::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("横になる")) {
            if (child->isFailed()) {
                setFailed();
                return;
            }

            if (!shouldWakeUp() &&
                !(mHasNoticeTarget && mAwakeTimer.value <= sead::Mathf::epsilon())) {
                if (auto* awareness = mActor->getAwareness()) {
                    awareness->disableSensor(0);
                    awareness->disableSensor(2);
                    if (!*mIsAwakenByHearing_s)
                        awareness->disableSensor(1);
                }
                changeChild("睡眠", nullptr);
            } else {
                changeToWakeUp();
            }
        } else if (isCurrentChild("睡眠")) {
            changeToWakeUp();
        } else if (isCurrentChild("起き上がる")) {
            if (*mIsWaitAfterAwaken_s)
                changeToWait();
            else
                setFinished();
        } else {
            setFinished();
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("横になる")) {
            s32 sensor = -1;
            if (auto* source = findNoticeTarget(&sensor)) {
                setNoticeTarget(sensor, source);
                if (*mIsWaitAfterAwaken_s)
                    changeToWait();
                else
                    setFinished();
            }
        } else if (isCurrentChild("睡眠")) {
            if (mHasNoticeTarget && mAwakeTimer.value <= sead::Mathf::epsilon()) {
                changeToWakeUp();
            } else {
                s32 sensor = -1;
                if (auto* source = findNoticeTarget(&sensor)) {
                    setNoticeTarget(sensor, source);
                    mHasNoticeTarget = true;
                }
            }
        }
    }

    if (isCurrentChild("睡眠") && shouldWakeUp())
        changeToWakeUp();

    if (mHasNoticeTarget)
        mAwakeTimer.update();
}

void SleepNormal::loadParams_() {
    getStaticParam(&mAwakeDelayTime_s, "AwakeDelayTime");
    getStaticParam(&mIsAwakenByHearing_s, "IsAwakenByHearing");
    getStaticParam(&mIsWaitAfterAwaken_s, "IsWaitAfterAwaken");
}

}  // namespace uking::ai
