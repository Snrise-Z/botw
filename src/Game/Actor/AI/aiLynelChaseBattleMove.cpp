#include "Game/Actor/AI/aiLynelChaseBattleMove.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LynelChaseBattleMove::LynelChaseBattleMove(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mTimer(mActor, 0.0f, 0.0f) {}

LynelChaseBattleMove::~LynelChaseBattleMove() = default;

bool LynelChaseBattleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelChaseBattleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(20.0f);

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    const sead::Vector3f diff = pos - *getEnemyTargetPos(mActor);
    const f32 dist = sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z);

    if (*mBaseDist_s + *mCloseStartDist_s < dist) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("近づき", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("追跡", &pack);
    }
}

// NON_MATCHING: codegen only. The original evaluates the speed of the rideable's current gear and
// discards the reference, which leaves the guard of the inlined accessor in the binary, and it
// keeps the child's vtable pointer in a register across the isFinished()/isFailed() checks
// instead of reloading it on each path. It also clamps the constant move type of the gear speed
// lookups with a branch rather than a comparison, and computes `clampMin` with a compare and
// select instead of a single maximum instruction. The values, the control flow and the resulting
// gear level are the same.
void LynelChaseBattleMove::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
            return;
        }
        if (!isCurrentChild("近づき")) {
            setFinished();
            return;
        }
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("追跡", &pack);
        return;
    }

    if (child->isChangeable()) {
        const sead::Vector3f pos = mActor->getMtx().getTranslation();
        const sead::Vector3f diff = pos - *getEnemyTargetPos(mActor);
        const f32 dist = sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z);

        // Give up on the chase once the target is too far away.
        if (*mBaseDist_s + *mOutDist_s < dist) {
            setFailed();
            return;
        }

        if (isCurrentChild("追跡") && *mBaseDist_s + *mCloseStartDist_s < dist) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("近づき", &pack);
            return;
        }
    }

    getCurrentChild()->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");

    mTimer.update();
    if (mTimer.getValue() <= sead::Mathf::epsilon()) {
        const s32 zone = getTargetDistanceZone();

        auto* rideable = mActor->getRideableUnchecked();
        if (!rideable)
            return;

        // The speed of the target, in units per frame.
        const sead::Vector3f velocity = *getEnemyTargetVelocity(mActor);
        const f32 target_speed =
            sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);

        const auto& controller = rideable->mASController;
        const s32 gear =
            controller.mRequestedGear == 0 ? controller.mCurrentGear : controller.mRequestedGear;

        const s32 min_gear = 2;
        s32 level = gear;
        if (zone == 0) {
            level = static_cast<s32>(sead::Mathf::clampMax(gear + 1, 4));
        } else if (zone == 1) {
            // The original evaluates the speed of the gear the rideable is currently in, using the
            // move type that has been requested, and discards it again.
            rideable->getGearSpeed(gear, controller.mRequestedGearType);

            const s32 gear_up = static_cast<s32>(sead::Mathf::clampMax(gear + 1, 4));
            const s32 gear_down = static_cast<s32>(sead::Mathf::clampMin(gear - 1, min_gear));
            const f32 speed = target_speed * 30.0f;

            // Speed up when the target moves faster than the next gear, slow down when it moves
            // slower than the previous gear.
            if (speed >= rideable->getGearSpeed(gear_up, 1).x * rideable->mBasePlayRate)
                level = gear_up;
            else if (speed <= rideable->getGearSpeed(gear_down, 1).x * rideable->mBasePlayRate)
                level = gear_down;
        } else if (zone == 2) {
            level = static_cast<s32>(sead::Mathf::clampMin(gear - 1, min_gear));
        }

        rideable->mGearType = 0;
        rideable->mGearCommand = level;
    }
}

// NON_MATCHING: codegen only. The components of the actor's front axis stay in floating point
// registers in this build where the original moves them through general purpose registers, which
// also changes the spill slot and the frame layout. The values and the comparisons are the same.
s32 LynelChaseBattleMove::getTargetDistanceZone() {
    auto* link = getEnemyTargetLink(mActor);
    if (!link)
        return 3;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);

    const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();

    // Project the vector to the target on the actor's front axis.
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    sead::Vector3f front = mActor->getMtx().getBase(2);
    front.normalize();
    const f32 dist = (target_pos - pos).dot(front);

    if (*mSpeedUpDist_s < dist)
        return 0;
    if (*mSlowDownDist_s > dist)
        return 2;
    return 1;
}

void LynelChaseBattleMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelChaseBattleMove::loadParams_() {
    getStaticParam(&mSlowDownDist_s, "SlowDownDist");
    getStaticParam(&mSpeedUpDist_s, "SpeedUpDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mCloseStartDist_s, "CloseStartDist");
}

}  // namespace uking::ai
