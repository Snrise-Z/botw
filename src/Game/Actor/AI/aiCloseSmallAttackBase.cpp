#include "Game/Actor/AI/aiCloseSmallAttackBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The compiler schedules the stores of the
// zero-initialized members and of the damage callback's vtable pointer in a different order;
// the fields that are initialized and their values are the same.
CloseSmallAttackBase::CloseSmallAttackBase(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CloseSmallAttackBase::~CloseSmallAttackBase() = default;

void CloseSmallAttackBase::onSmallAttackStart() {}

void CloseSmallAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsSmallAttack = false;

    const f32 actor_x = mActor->getMtx().m[0][3];
    const f32 actor_z = mActor->getMtx().m[2][3];
    const f32 dx = actor_x - mTargetPos_d->x;
    const f32 dz = actor_z - mTargetPos_d->z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    if (dist < *mCloseRadius_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild(getSmallAttackActionName(), &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild(getStepActionName(), &pack);
    }

    if (*mIsIgnoreSmallHit_s)
        uking::ai::addDamageCallback(mActor, 4, &mDamageCallback);
}

void CloseSmallAttackBase::leave_() {
    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);
}

void CloseSmallAttackBase::calc_() {
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild(getStepActionName())) {
            setFinished();
            return;
        }

        const f32 actor_x = mActor->getMtx().m[0][3];
        const f32 actor_z = mActor->getMtx().m[2][3];
        const f32 dx = actor_x - mTargetPos_d->x;
        const f32 dz = actor_z - mTargetPos_d->z;
        const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

        if (dist < *mCloseRadius_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s)) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild(getSmallAttackActionName(), &pack);
        } else {
            setFailed();
            return;
        }
    }

    child->setDynamicParam(*mTargetPos_d, "TargetPos");
}

bool CloseSmallAttackBase::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    if (!isCurrentChild(getSmallAttackActionName()))
        return false;

    return getCurrentChild()->isFinished();
}

bool CloseSmallAttackBase::isChangeable() const {
    if (isFinished())
        return true;

    return isFailed();
}

void CloseSmallAttackBase::loadParams_() {
    getStaticParam(&mCloseRadius_s, "CloseRadius");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
