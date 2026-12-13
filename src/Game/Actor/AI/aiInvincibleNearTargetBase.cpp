#include "Game/Actor/AI/aiInvincibleNearTargetBase.h"

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

// NON_MATCHING: the stores for the independent member initializers are emitted in a different
// order; the stored values are identical.
InvincibleNearTargetBase::InvincibleNearTargetBase(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

InvincibleNearTargetBase::~InvincibleNearTargetBase() = default;

bool InvincibleNearTargetBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

f32 InvincibleNearTargetBase::getDistanceToTarget() {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    return (actor_pos - *mTargetPos_d).length();
}

void InvincibleNearTargetBase::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 distance = getDistanceToTarget();

    if (!getActor()->getRootAi()->mPrevRootAiFlags.isOnBit(
            int(ksys::act::ai::RootAiFlag2::Guarding))) {
        if (shouldStartGuard(distance)) {
            changeToGuardStart();
            return;
        }

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("通常", &pack);
    } else {
        setInvincible(true);
        mDamageCallback.mAlwaysNullify = true;

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("ガード待機", &pack);
    }
}

void InvincibleNearTargetBase::leave_() {
    setInvincible(false);
}

// NON_MATCHING: the logic is identical, but the compiler assigns the stack slots of the local
// SafeString temporaries and the InlineParamPack in the opposite order, so every frame-relative
// access differs.
void InvincibleNearTargetBase::calc_() {
    const f32 distance = getDistanceToTarget();

    auto* child = getCurrentChild();
    child->setDynamicParam(*mTargetPos_d, "TargetPos");

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ガード開始") || isCurrentChild("高速ガード開始")) {
            setInvincible(true);
            mDamageCallback.mAlwaysNullify = true;

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("ガード待機", &pack);
        } else if (isCurrentChild("ガード待機")) {
            setInvincible(false);

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("ガード終了", &pack);
        } else if (isCurrentChild("ガード終了")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("通常", &pack);
        } else if (child->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
        return;
    }

    if (!child->isChangeable())
        return;

    if (isCurrentChild("通常") || isCurrentChild("ガード終了")) {
        if (shouldStartFastGuard(distance)) {
            changeToFastGuardStartChild();
        } else if (shouldStartGuard(distance)) {
            changeToGuardStart();
        }
    } else if (isCurrentChild("ガード待機")) {
        if (shouldEnd(distance)) {
            setInvincible(false);

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("ガード終了", &pack);
        }
    }
}

bool InvincibleNearTargetBase::isChangeable() const {
    auto* child = getCurrentChild();
    if (!child->isChangeable())
        return false;

    return isCurrentChild("通常");
}

bool InvincibleNearTargetBase::shouldStartGuard(f32 distance) {
    const f32 guard_dist = *mBaseDist_s + *mGuardStartDist_s;
    return guard_dist + uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s) >= distance;
}

bool InvincibleNearTargetBase::shouldStartFastGuard(f32 /*distance*/) {
    return false;
}

bool InvincibleNearTargetBase::shouldEnd(f32 distance) {
    const f32 guard_dist = *mBaseDist_s + *mGuardEndDist_s;
    return guard_dist + uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s) < distance;
}

void InvincibleNearTargetBase::setInvincible(bool enable) {
    auto* damage_mgr = getActor()->getDamageMgr();
    if (!enable) {
        damage_mgr->removeDamageCallback(&mDamageCallback);
    } else if (!mDamageCallback.mDamageManager) {
        damage_mgr->addDamageCallback(4, &mDamageCallback);
    }
}

bool InvincibleNearTargetBase::isInvincibleOnGuardStart() {
    return false;
}

void InvincibleNearTargetBase::changeToGuardStart() {
    if (isInvincibleOnGuardStart()) {
        setInvincible(true);
        mDamageCallback.mAlwaysNullify = false;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("ガード開始", &pack);
}

void InvincibleNearTargetBase::changeToFastGuardStartChild() {
    if (isInvincibleOnGuardStart()) {
        setInvincible(true);
        mDamageCallback.mAlwaysNullify = false;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("高速ガード開始", &pack);
}

void InvincibleNearTargetBase::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mGuardStartDist_s, "GuardStartDist");
    getStaticParam(&mGuardEndDist_s, "GuardEndDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
