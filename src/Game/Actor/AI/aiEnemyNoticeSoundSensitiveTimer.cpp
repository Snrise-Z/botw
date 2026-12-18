#include "Game/Actor/AI/aiEnemyNoticeSoundSensitiveTimer.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

EnemyNoticeSoundSensitiveTimer::EnemyNoticeSoundSensitiveTimer(const InitArg& arg)
    : EnemyNoticeSoundSensitive(arg) {}

EnemyNoticeSoundSensitiveTimer::~EnemyNoticeSoundSensitiveTimer() = default;

bool EnemyNoticeSoundSensitiveTimer::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    if (isCurrentChild("行動") && getCurrentChild()->isFinished())
        return true;

    if (!getCurrentChild()->isChangeable())
        return false;

    return mTimer <= 0.0f;
}

bool EnemyNoticeSoundSensitiveTimer::init_(sead::Heap* heap) {
    return EnemyNoticeSoundSensitive::init_(heap);
}

void EnemyNoticeSoundSensitiveTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNoticeSoundSensitive::enter_(params);
    mTimer = static_cast<f32>(*mTimer_s);
}

void EnemyNoticeSoundSensitiveTimer::calc_() {
    EnemyNoticeSoundSensitive::calc_();
    if (isCurrentChild("行動"))
        ksys::Timer::update(&mTimer, -1.0f);
}

void EnemyNoticeSoundSensitiveTimer::leave_() {
    EnemyNoticeSoundSensitive::leave_();
}

void EnemyNoticeSoundSensitiveTimer::loadParams_() {
    EnemyNoticeSoundSensitive::loadParams_();
    getStaticParam(&mTimer_s, "Timer");
}

void EnemyNoticeSoundSensitiveTimer::onSoundDetected() {
    mTimer = static_cast<f32>(*mTimer_s);
}

}  // namespace uking::ai
