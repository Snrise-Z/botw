#include "Game/Actor/AI/behaviorEyeBlink.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/actEnemy.h"
#include "KingSystem/System/Timer.h"

namespace uking::behavior {

EyeBlink::EyeBlink(const InitArg& arg) : Behavior(arg) {}

EyeBlink::~EyeBlink() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        act::unbindEnemyEyeLidBones(&enemy->getEyeLidBones());
}

void EyeBlink::calc() {
    ksys::Timer::update(&mTimer, -1.0f);
    if (mTimer <= 0.0f) {
        if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
            enemy->getEyeLidBones().startBlink(*mBlinkCount);
            const u32 min = u32(*mTimerMin);
            const u32 max = u32(*mTimerMax);
            mTimer = static_cast<f32>(s32(sead::GlobalRandom::instance()->getU32(max - min) + min));
        }
    }
}

void EyeBlink::leave() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        auto& lids = enemy->getEyeLidBones();
        if (lids.mPhaseTimer <= 0.0f)
            act::unbindEnemyEyeLidBones(&lids);
        else
            lids.mUnbindPending = true;
    }
}

void EyeBlink::loadParams() {
    getS32(&mTimerMin, "TimerMin");
    getS32(&mTimerMax, "TimerMax");
    getS32(&mBlinkCount, "BlinkCount");
    getString(&mLeftEyeLidName, "LeftEyeLidName");
    getString(&mRightEyeLidName, "RightEyeLidName");
    getVec3Static(&mCloseOffset, "CloseOffset");
}

}  // namespace uking::behavior
