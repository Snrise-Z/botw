#include "Game/Actor/AI/aiRangeObstacleCheck.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

RangeObstacleCheck::RangeObstacleCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RangeObstacleCheck::~RangeObstacleCheck() = default;

bool RangeObstacleCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler keeps the target position and the cone
// position/direction in different registers and uses paired stores for the position components;
// the stored values and control flow are identical.
void RangeObstacleCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mActor) {
        const f32 range = *mRangeDist_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
        const sead::Matrix34f& mtx = mActor->getMtx();
        if (!uking::act::isPosInConeAndUnobstructed(
                *mTargetPos_d, mtx.getTranslation(),
                sead::Vector3f(mtx(0, 2), mtx(1, 2), mtx(2, 2)), range, *mHeightMin_s,
                *mHeightMax_s, sead::Mathf::pi(), sead::Mathf::maxNumber(), 0.8f)) {
            mTimerMin = 10;
            mTimerMax = 15;

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("レンジ外", &pack);
            return;
        }
    }

    mTimerMin = 10;
    mTimerMax = 15;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("レンジ内", &pack);
}

void RangeObstacleCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: pure codegen difference. The compiler orders the target position and cone
// position/direction loads differently and uses paired stores for the position components; register
// allocation of the timer bounds and the random value also differs. The values and control flow are
// identical.
void RangeObstacleCheck::calc_() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");

    if (!getCurrentChild()->isChangeable())
        return;

    const bool is_out_of_range = isCurrentChild("レンジ外");

    bool in_range = true;
    if (mActor) {
        const f32 range = *mRangeDist_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
        const sead::Matrix34f& mtx = mActor->getMtx();
        in_range = uking::act::isPosInConeAndUnobstructed(
            *mTargetPos_d, mtx.getTranslation(), sead::Vector3f(mtx(0, 2), mtx(1, 2), mtx(2, 2)),
            range, *mHeightMin_s, *mHeightMax_s, sead::Mathf::pi(), sead::Mathf::maxNumber(), 0.8f);
    }

    if (!is_out_of_range) {
        if (in_range) {
            s32 value = mTimerMin;
            if (mTimerMax != mTimerMin)
                value = static_cast<s32>(
                            sead::GlobalRandom::instance()->getU32(mTimerMax - mTimerMin)) +
                        value;
            mTimer = static_cast<f32>(value);
        } else {
            ksys::Timer::update(&mTimer, -1.0f);
        }
        if (mTimer <= 0.0f) {
            mTimerMin = 10;
            mTimerMax = 15;

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("レンジ外", &pack);
        }
    } else {
        if (in_range) {
            ksys::Timer::update(&mTimer, -1.0f);
        } else {
            s32 value = mTimerMin;
            if (mTimerMax != mTimerMin)
                value = static_cast<s32>(
                            sead::GlobalRandom::instance()->getU32(mTimerMax - mTimerMin)) +
                        value;
            mTimer = static_cast<f32>(value);
        }
        if (mTimer <= 0.0f) {
            mTimerMin = 10;
            mTimerMax = 15;

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("レンジ内", &pack);
        }
    }
}

void RangeObstacleCheck::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRangeDist_s, "RangeDist");
    getStaticParam(&mHeightMin_s, "HeightMin");
    getStaticParam(&mHeightMax_s, "HeightMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool RangeObstacleCheck::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool RangeObstacleCheck::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool RangeObstacleCheck::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
