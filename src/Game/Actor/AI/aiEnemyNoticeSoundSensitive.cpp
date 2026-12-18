#include "Game/Actor/AI/aiEnemyNoticeSoundSensitive.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiIsEnemySearchTargetFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

namespace {

/// @return whether the actor's hearing sensor has no source that is an enemy or a search target.
bool hasNoSearchTarget(ksys::act::Actor* actor) {
    auto* awareness = actor->getAwareness();
    if (!awareness)
        return false;

    IsEnemySearchTargetFilter filter(actor);
    if (auto* hearing = awareness->getSensor(1))
        return hearing->getSourcePool().getNextSource(&filter) == nullptr;

    return true;
}

}  // namespace

EnemyNoticeSoundSensitive::EnemyNoticeSoundSensitive(const InitArg& arg)
    : EnemyNoticeSoundWithUI(arg) {}

EnemyNoticeSoundSensitive::~EnemyNoticeSoundSensitive() = default;

bool EnemyNoticeSoundSensitive::init_(sead::Heap* heap) {
    return EnemyNoticeSoundWithUI::init_(heap);
}

void EnemyNoticeSoundSensitive::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNoticeSoundWithUI::enter_(params);
    mNoticeTimerMin = 5;
    mNoticeTimerMax = 7;
}

// NON_MATCHING: pure codegen difference. The compiler keeps the wait-and-rearm block inline right
// after the branch that selects it instead of at the end of the function, and keeps the address of
// the filter on the stack in a callee-saved register across the source pool lookup. The values,
// the calls and the outcomes of every branch are the same.
void EnemyNoticeSoundSensitive::calc_() {
    const bool is_no_search_target = hasNoSearchTarget(getActor());

    if (!is_no_search_target) {
        if (mNoticeTimer <= 0.0f && getCurrentChild()->isChangeable()) {
            mNoticeTimerMin = 5;
            mNoticeTimerMax = 7;
            onSoundDetected();
            return;
        }

        // A target is present but it cannot be noticed right now; wait for a random while.
        s32 time = mNoticeTimerMin;
        if (mNoticeTimerMax != time)
            time += sead::GlobalRandom::instance()->getU32(mNoticeTimerMax - time);
        mNoticeTimer = static_cast<f32>(time);
    } else {
        // No target yet, so keep waiting before a sound may be noticed.
        ksys::Timer::update(&mNoticeTimer, -1.0f);
    }

    EnemyNoticeSoundWithUI::calc_();
}

void EnemyNoticeSoundSensitive::leave_() {
    EnemyNoticeSoundWithUI::leave_();
}

void EnemyNoticeSoundSensitive::loadParams_() {
    EnemyNoticeSoundWithUI::loadParams_();
}

void EnemyNoticeSoundSensitive::onSoundDetected() {
    changeToNoticeChildMaybe();
}

}  // namespace uking::ai
