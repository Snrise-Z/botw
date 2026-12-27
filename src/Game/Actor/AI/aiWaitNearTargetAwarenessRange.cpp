#include "Game/Actor/AI/aiWaitNearTargetAwarenessRange.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNavSearchControl.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensorParam.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensorParam.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

namespace {
constexpr f32 RepathInterval = 30.0f;

uking::act::NavSearchControl* getSearchControl(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(actor);
    return enemy ? enemy->getNavSearchControl() : nullptr;
}
}  // namespace

WaitNearTargetAwarenessRange::WaitNearTargetAwarenessRange(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

WaitNearTargetAwarenessRange::~WaitNearTargetAwarenessRange() = default;

bool WaitNearTargetAwarenessRange::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline f32 WaitNearTargetAwarenessRange::getTargetDistanceXZ() const {
    const auto diff = mActor->getMtx().getTranslation() - *mTargetPos_d;
    return sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z);
}

inline void WaitNearTargetAwarenessRange::changeWithTargetPos(const char* child) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild(child, &pack);
}

inline void WaitNearTargetAwarenessRange::requestPath(bool only_if_needed) {
    auto* control = getSearchControl(mActor);
    if (!control || (only_if_needed && control->getState() == 1))
        return;
    if (auto* nav = control->getImpl()) {
        nav->setGoalPos(*mTargetPos_d);
        control->setState(0);
    }
}

void WaitNearTargetAwarenessRange::enter_(ksys::act::ai::InlineParamPack* params) {
    mRepathTimer.reset(RepathInterval);
    const f32 distance = getTargetDistanceXZ();
    if (*mStartCloseDist_s + getSensorRangeOffsetByType() <= distance) {
        if (*mUseNavMeshRequest_s) {
            requestPath(false);
            changeWithTargetPos("待機");
        } else {
            changeWithTargetPos("近づき");
        }
    } else {
        changeWithTargetPos("待機");
    }
}

void WaitNearTargetAwarenessRange::calc_() {
    const f32 distance = getTargetDistanceXZ();
    auto* child = getCurrentChild();
    child->setDynamicParam(*mTargetPos_d, "TargetPos");

    if (child->isFinished() || child->isFailed()) {
        if (*mOutDist_s + getSensorRangeOffsetByType() <= distance ||
            (isCurrentChild("待機") && child->isFailed())) {
            setFailed();
        } else {
            changeWithTargetPos("待機");
        }
    } else if (child->isChangeable()) {
        if (*mOutDist_s + getSensorRangeOffsetByType() <= distance) {
            setFailed();
            return;
        }
        if (isCurrentChild("待機")) {
            if (*mStartCloseDist_s + getSensorRangeOffsetByType() <= distance) {
                if (!*mUseNavMeshRequest_s) {
                    changeWithTargetPos("近づき");
                    return;
                }
                auto* control = getSearchControl(mActor);
                if (control && control->getState() == 1) {
                    changeWithTargetPos("近づき");
                    return;
                }
            }
        } else if (*mEndCloseDist_s + getSensorRangeOffsetByType() > distance) {
            changeWithTargetPos("待機");
        }
    }

    if (*mUseNavMeshRequest_s) {
        if (mRepathTimer.value <= sead::Mathf::epsilon()) {
            requestPath(true);
            mRepathTimer.reset(RepathInterval);
        } else {
            mRepathTimer.update();
        }
    }
}

void WaitNearTargetAwarenessRange::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WaitNearTargetAwarenessRange::loadParams_() {
    getStaticParam(&mAddAwarenessRangeType_s, "AddAwarenessRangeType");
    getStaticParam(&mStartCloseDist_s, "StartCloseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mEndCloseDist_s, "EndCloseDist");
    getStaticParam(&mUseNavMeshRequest_s, "UseNavMeshRequest");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

f32 WaitNearTargetAwarenessRange::getSensorRangeOffsetByType() const {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return 0.0f;

    switch (*mAddAwarenessRangeType_s) {
    case 1: {
        ksys::act::AwarenessSightSensorParam param;
        auto* sensor = awareness->mSightSensor;
        if (sensor && sensor->getParam(&param))
            return param.mRadius;
        break;
    }
    case 2: {
        ksys::act::AwarenessHearingSensorParam param;
        auto* sensor = awareness->mHearingSensor;
        if (sensor && sensor->getParam(&param))
            return param.mRadius;
        break;
    }
    case 3: {
        ksys::act::AwarenessWorrySensorParam param;
        auto* sensor = awareness->mWorrySensor;
        if (sensor && sensor->getParam(&param))
            return param.mRadius;
        break;
    }
    case 4: {
        ksys::act::AwarenessSightSensorParam param;
        auto* sensor = awareness->mSightSensor;
        if (sensor && sensor->getParam(&param))
            return param.mAlertRadius;
        break;
    }
    }
    return 0.0f;
}

}  // namespace uking::ai
