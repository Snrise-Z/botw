#include "Game/Actor/AI/aiInvincibleNearTarget.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

InvincibleNearTarget::InvincibleNearTarget(const InitArg& arg) : InvincibleNearTargetBase(arg) {}

InvincibleNearTarget::~InvincibleNearTarget() = default;

bool InvincibleNearTarget::init_(sead::Heap* heap) {
    return InvincibleNearTargetBase::init_(heap);
}

void InvincibleNearTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 guard_end_time = *mGuardEndTime_s;
    mGuardTimeMin = guard_end_time;
    mGuardTimeMax = guard_end_time;
    mGuardTimer = static_cast<f32>(guard_end_time);
    InvincibleNearTargetBase::enter_(params);
}

// NON_MATCHING: codegen only. This compiler calls getDistanceToTarget before loading the
// shouldEndGuard slot from the vtable and rematerialises the address of mGuardTimer for each use,
// whereas the original loads the slot first and keeps the timer address in a callee-saved
// register. The calls made, the values computed and the branches taken are identical.
void InvincibleNearTarget::calc_() {
    const f32 distance = getDistanceToTarget();

    if (shouldEndGuard(distance)) {
        ksys::Timer::update(&mGuardTimer, -1.0f);
    } else if (mGuardTimeMin != mGuardTimeMax) {
        mGuardTimer = static_cast<f32>(
            sead::GlobalRandom::instance()->getS32Range(mGuardTimeMin, mGuardTimeMax));
    }

    InvincibleNearTargetBase::calc_();
}

bool InvincibleNearTarget::shouldStartFastGuard(f32 /*distance*/) {
    auto* target_link = getEnemyTargetLink(mActor);
    if (!target_link || !ksys::act::isPlayerProfile(target_link))
        return false;

    if (!isTargetPlayerAimingAtEnemyMaybe(mActor, *mGuardStartAngle_s, false))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&uking::act::PlayerInfo::getSomeProcLink(), &accessor);
    return uking::act::PlayerBase::isInBowShootState(accessor);
}

bool InvincibleNearTarget::shouldEnd(f32 /*distance*/) {
    return mGuardTimer <= 0.0f;
}

bool InvincibleNearTarget::shouldEndGuard(f32 distance) {
    auto* target_link = getEnemyTargetLink(mActor);
    const bool is_player = target_link && ksys::act::isPlayerProfile(target_link);
    const bool should_end = InvincibleNearTargetBase::shouldEnd(distance);

    if (!is_player)
        return should_end;

    if (!should_end)
        return false;

    return !isTargetPlayerAimingAtEnemyMaybe(mActor, *mGuardEndAngle_s, true);
}

bool InvincibleNearTarget::isInvincibleOnGuardStart() {
    return true;
}

void InvincibleNearTarget::leave_() {
    InvincibleNearTargetBase::leave_();
}

void InvincibleNearTarget::loadParams_() {
    InvincibleNearTargetBase::loadParams_();
    getStaticParam(&mGuardEndTime_s, "GuardEndTime");
    getStaticParam(&mGuardStartAngle_s, "GuardStartAngle");
    getStaticParam(&mGuardEndAngle_s, "GuardEndAngle");
}

}  // namespace uking::ai
