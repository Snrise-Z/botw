#include "Game/Actor/actWizzrobeMagicWeatherUnit.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/actCombatActor.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking {

WizzrobeMagicWeatherUnit::WizzrobeMagicWeatherUnit(ksys::act::Actor* actor)
    : mStartASName(sead::SafeString::cEmptyString), mStopASName(sead::SafeString::cEmptyString),
      mActor(actor) {}

void WizzrobeMagicWeatherUnit::init(const sead::SafeString& start_as_name,
                                    const sead::SafeString& stop_as_name, s32 magic_target_idx) {
    mStartASName = start_as_name;
    mStopASName = stop_as_name;
    mMagicTargetIdx = magic_target_idx;
    mAnimationState = AnimationState::Idle;
    mRequestState = RequestState::None;
}

// NON_MATCHING: the compiler swaps the climate argument loads, tests the equivalent stop
// states in a different order and swaps two argument moves for the final animation call.
void WizzrobeMagicWeatherUnit::update() {
    if (mIsRequestActive) {
        const auto* life = mActor->getLife();
        if ((life && *life <= 0) || !ai::hasEnemyTarget(mActor) ||
            !act::canCurrentClimateHaveWizzrobeWeather(
                &act::DamageInfoMgr::instance()->getWizzrobeWeatherRequest(), mMagicWeatherType)) {
            stop();
        } else if (!act::isWizzrobeWeatherActiveForActor(
                       &act::DamageInfoMgr::instance()->getWizzrobeWeatherRequest(), mActor)) {
            stop();
        }
    }

    if (mAnimationState == AnimationState::Stopping)
        mAnimationState = AnimationState::Idle;
    if (mRequestState == RequestState::None)
        return;

    auto* combat_actor = sead::DynamicCast<act::CombatActor>(mActor);
    if (combat_actor && combat_actor->hasElementState(3))
        return;

    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    if (mRequestState == RequestState::Prepare) {
        if (mAnimationState == AnimationState::Started) {
            mRequestState = RequestState::None;
        } else if (mAnimationState == AnimationState::Idle) {
            mAnimationState = AnimationState::Started;
            mRequestState = RequestState::None;
            as_list->startAnimationMaybe(-1.0f, -1.0f, mStartASName, mMagicTargetIdx, 0, true);
        }
    }

    if (mRequestState == RequestState::Stop) {
        if (mAnimationState == AnimationState::Stopping ||
            mAnimationState == AnimationState::Idle) {
            mRequestState = RequestState::None;
        } else if (mAnimationState == AnimationState::Started) {
            mAnimationState = AnimationState::Stopping;
            mRequestState = RequestState::None;
            as_list->startAnimationMaybe(-1.0f, -1.0f, mStopASName, mMagicTargetIdx, 0, true);
        }
    }
}

void WizzrobeMagicWeatherUnit::stop() {
    act::clearWizzrobeWeatherRequestForActor(
        &act::DamageInfoMgr::instance()->getWizzrobeWeatherRequest(), mActor);
    mRequestState = RequestState::Stop;
    mIsRequestActive = false;
}

}  // namespace uking
