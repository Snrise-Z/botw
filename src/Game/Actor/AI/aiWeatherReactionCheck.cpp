#include "Game/Actor/AI/aiWeatherReactionCheck.h"

#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking::ai {

WeatherReactionCheck::WeatherReactionCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WeatherReactionCheck::~WeatherReactionCheck() = default;

bool WeatherReactionCheck::isFailed() const {
    auto* child = getCurrentChild();
    if (!child->isFailed())
        return false;
    if (*mIsReturnNormal_s)
        return isCurrentChild("通常");
    return true;
}

bool WeatherReactionCheck::isFinished() const {
    auto* child = getCurrentChild();
    if (!child->isFinished())
        return false;
    if (*mIsReturnNormal_s)
        return isCurrentChild("通常");
    return true;
}

bool WeatherReactionCheck::isChangeable() const {
    if (*mIsForceChangeable_s)
        return true;
    return ksys::act::ai::Ai::isChangeable();
}

bool WeatherReactionCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WeatherReactionCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    startReactionTimerMaybe();
    changeChild("通常", params);
}

// The original has no out-of-line copy of this helper: it is inlined into enter_ and calc_.
inline void WeatherReactionCheck::startReactionTimerMaybe() {
    auto* damage_info_mgr = uking::act::DamageInfoMgr::instance();
    if ((*mIsReactionRain_s && damage_info_mgr->hasRainJustStarted()) ||
        (*mIsReactionSnow_s && damage_info_mgr->hasSnowJustStarted())) {
        if (mFlags.isOn(Flag::IsReactionPending))
            return;

        // Pick a random delay in [0, RandTime) frames.
        mFlags.set(Flag::IsReactionPending);
        const s32 rand_time = *mRandTime_s;
        const s32 delay = static_cast<s32>(sead::GlobalRandom::instance()->getU32(rand_time));
        mTimer = delay;
    }
}

// NON_MATCHING: pure codegen difference. The compiler keeps the address of mTimer in a saved
// register from the delay decrement to the final delay check instead of recomputing it, so the
// child pointer ends up in a different saved register and the stack frame is slightly larger.
// Every call, branch and stored value is identical.
void WeatherReactionCheck::calc_() {
    startReactionTimerMaybe();

    if (mTimer > 0.0f) {
        if (auto* lod_state = mActor->getLodState())
            mTimer -= lod_state->getTimeScale();
        ksys::Timer::update(&mTimer, -1.0f);
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        // Go back to the normal child before reporting the result, unless the action is already
        // running it.
        if (*mIsReturnNormal_s && !isCurrentChild("通常")) {
            changeChild("通常", nullptr);
            return;
        }

        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    // Once the delay has elapsed, react to the current weather if it is the one this action
    // handles.
    if (child->isChangeable() && mFlags.isOn(Flag::IsReactionPending) && mTimer <= 0.0f) {
        mFlags.reset(Flag::IsReactionPending);

        if (auto* weather_mgr = ksys::world::getWeatherMgr()) {
            if (*mIsReactionRain_s && weather_mgr->isRaining()) {
                changeChild("雨", nullptr);
                return;
            }
        }

        if (auto* weather_mgr = ksys::world::getWeatherMgr()) {
            if (*mIsReactionSnow_s && weather_mgr->isSnowing()) {
                changeChild("雪", nullptr);
                return;
            }
        }
    }
}

void WeatherReactionCheck::leave_() {
    ksys::act::ai::Ai::leave_();
    mFlags.reset(Flag::IsReactionPending);
}

void WeatherReactionCheck::loadParams_() {
    getStaticParam(&mRandTime_s, "RandTime");
    getStaticParam(&mIsReactionRain_s, "IsReactionRain");
    getStaticParam(&mIsReactionSnow_s, "IsReactionSnow");
    getStaticParam(&mIsReturnNormal_s, "IsReturnNormal");
    getStaticParam(&mIsForceChangeable_s, "IsForceChangeable");
}

}  // namespace uking::ai
