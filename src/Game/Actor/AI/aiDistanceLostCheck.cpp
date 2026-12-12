#include "Game/Actor/AI/aiDistanceLostCheck.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensorParam.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensorParam.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

DistanceLostCheck::DistanceLostCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DistanceLostCheck::~DistanceLostCheck() = default;

bool DistanceLostCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DistanceLostCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    mAwarenessRange = 0.0f;

    auto* awareness = mActor->getAwareness();
    if (awareness) {
        switch (*mAddAwarenessRangeType_s) {
        case 1: {
            ksys::act::AwarenessSightSensorParam param;
            auto* sensor = awareness->mSightSensor;
            if (sensor && sensor->getParam(&param))
                mAwarenessRange = param.mRadius;
            break;
        }
        case 2: {
            ksys::act::AwarenessHearingSensorParam param;
            auto* sensor = awareness->mHearingSensor;
            if (sensor && sensor->getParam(&param))
                mAwarenessRange = param.mRadius;
            break;
        }
        case 3: {
            ksys::act::AwarenessWorrySensorParam param;
            auto* sensor = awareness->mWorrySensor;
            if (sensor && sensor->getParam(&param))
                mAwarenessRange = param.mRadius;
            break;
        }
        case 4: {
            ksys::act::AwarenessSightSensorParam param;
            auto* sensor = awareness->mSightSensor;
            if (sensor && sensor->getParam(&param))
                mAwarenessRange = param.mFarRadius;
            break;
        }
        default:
            break;
        }
    }

    const s32 lost_timer = *mLostTimer_s;
    const s32 lost_timer_max = static_cast<s32>(lost_timer * 1.1f);
    mLostTimerMin = sead::Mathi::min(lost_timer, lost_timer_max);
    mLostTimerMax = sead::Mathi::max(lost_timer, lost_timer_max);
    s32 value = mLostTimerMin;
    if (mLostTimerMax != mLostTimerMin)
        value = sead::GlobalRandom::instance()->getU32(mLostTimerMax - mLostTimerMin) + value;
    mLostTimer = static_cast<f32>(value);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("発見行動", &pack);
}

void DistanceLostCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DistanceLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mAddAwarenessRangeType_s, "AddAwarenessRangeType");
    getStaticParam(&mLostRange_s, "LostRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool DistanceLostCheck::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool DistanceLostCheck::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool DistanceLostCheck::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

// NON_MATCHING: pure register allocation difference. The squared lost range is accumulated into a
// different floating-point register than in the original; every instruction is otherwise identical.
bool DistanceLostCheck::isTargetLost() const {
    return isBeyondLostDistance();
}

// NON_MATCHING: pure register allocation difference. The squared lost range is accumulated into a
// different floating-point register than in the original; every instruction is otherwise identical.
bool DistanceLostCheck::isBeyondLostDistance() const {
    const f32 distance_sq = (mActor->getMtx().getTranslation() - *mTargetPos_d).squaredLength();
    return distance_sq > sead::Mathf::square(*mLostRange_s + mAwarenessRange);
}

void DistanceLostCheck::calc_() {
    f32& lost_timer = mLostTimer;
    if (isTargetLost()) {
        ksys::Timer::update(&lost_timer, -1.0f);
    } else {
        s32 value = mLostTimerMin;
        if (mLostTimerMax != mLostTimerMin)
            value = static_cast<s32>(
                        sead::GlobalRandom::instance()->getU32(mLostTimerMax - mLostTimerMin)) +
                    value;
        lost_timer = static_cast<f32>(value);
    }

    auto* child = getCurrentChild();
    if (child->isChangeable() && mLostTimer <= 0.0f)
        setFailed();

    child->getDynamicParamImpl<sead::Vector3f>(
        mTargetPos_d, "TargetPos",
        &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f, ksys::AIDefParamType::Vec3>);
}

}  // namespace uking::ai
