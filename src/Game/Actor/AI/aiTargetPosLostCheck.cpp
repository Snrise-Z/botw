#include "Game/Actor/AI/aiTargetPosLostCheck.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

TargetPosLostCheck::TargetPosLostCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetPosLostCheck::~TargetPosLostCheck() = default;

bool TargetPosLostCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetPosLostCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 lost_timer = *mLostTimer_s;
    const s32 lost_timer_max = static_cast<s32>(lost_timer * 1.1f);
    mLostTimerMin = sead::Mathi::min(lost_timer, lost_timer_max);
    mLostTimerMax = sead::Mathi::max(lost_timer, lost_timer_max);
    s32 value = mLostTimerMin;
    if (mLostTimerMax != mLostTimerMin)
        value = static_cast<s32>(
                    sead::GlobalRandom::instance()->getU32(mLostTimerMax - mLostTimerMin)) +
                value;
    mLostTimer = static_cast<f32>(value);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("発見行動", &pack);
}

void TargetPosLostCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetPosLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TargetPosLostCheck::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool TargetPosLostCheck::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool TargetPosLostCheck::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void TargetPosLostCheck::calc_() {
    f32& timer = mLostTimer;
    if (uking::act::cannotSeeEnemyTarget(mActor, *mLostRange_s, *mLostVMin_s, *mLostVMax_s)) {
        ksys::Timer::update(&timer, -1.0f);
    } else {
        s32 value = mLostTimerMin;
        if (mLostTimerMax != mLostTimerMin)
            value = static_cast<s32>(
                        sead::GlobalRandom::instance()->getU32(mLostTimerMax - mLostTimerMin)) +
                    value;
        timer = static_cast<f32>(value);
    }

    auto* child = getCurrentChild();
    if (child->isChangeable() && timer <= 0.0f)
        setFailed();

    child->setDynamicParam(*mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
