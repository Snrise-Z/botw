#include "Game/Actor/AI/aiTargetLostCheck.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

TargetLostCheck::TargetLostCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetLostCheck::~TargetLostCheck() = default;

bool TargetLostCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetLostCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 lost_timer = *mLostTimer_s;
    const s32 lost_timer_max = static_cast<s32>(lost_timer * 1.1f);
    mLostTimerMin = sead::Mathi::min(lost_timer, lost_timer_max);
    mLostTimerMax = sead::Mathi::max(lost_timer, lost_timer_max);
    s32 value = mLostTimerMin;
    if (mLostTimerMax != mLostTimerMin)
        value = sead::GlobalRandom::instance()->getU32(mLostTimerMax - mLostTimerMin) + value;
    mLostTimer = static_cast<f32>(value);

    changeChild("発見行動", params);
}

void TargetLostCheck::calc_() {
    f32& timer = mLostTimer;

    // The target counts as lost unless the enemy still has a live target it can see.
    bool is_lost = true;
    if (hasEnemyTarget(mActor)) {
        switch (getEnemyTargetStateMaybe(mActor)) {
        case 2:
        case 5:
            is_lost = false;
            break;
        case 3:
            is_lost = *mIsLostByScaffold_s;
            break;
        case 4:
            if (!*mIsLostByTeached_s)
                is_lost = false;
            break;
        default:
            break;
        }
    }

    if (!is_lost) {
        s32 value = mLostTimerMin;
        if (mLostTimerMax != mLostTimerMin)
            value = sead::GlobalRandom::instance()->getU32(mLostTimerMax - mLostTimerMin) + value;
        timer = static_cast<f32>(value);
    } else {
        ksys::Timer::update(&timer, -1.0f);
    }

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed() && child->isChangeable() && mLostTimer <= 0.0f)
        setFailed();
}

void TargetLostCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mIsLostByScaffold_s, "IsLostByScaffold");
    getStaticParam(&mIsLostByTeached_s, "IsLostByTeached");
}

bool TargetLostCheck::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool TargetLostCheck::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
