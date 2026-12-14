#include "Game/Actor/AI/aiSeqPursuit.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SeqPursuit::SeqPursuit(const InitArg& arg) : SeqTwoAction(arg) {}

SeqPursuit::~SeqPursuit() = default;

bool SeqPursuit::init_(sead::Heap* heap) {
    return SeqTwoAction::init_(heap);
}

void SeqPursuit::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqTwoAction::enter_(params);

    mIsPursuitBlocked = false;
    const s32 chance = sead::GlobalRandom::instance()->getU32(100);
    mShouldPursue = chance < *mPursuitPer_s;
}

void SeqPursuit::calc_() {
    if (uking::act::hasAttackInfo(mActor)) {
        auto* attack = uking::act::getAttackInfo(mActor, 0);
        if (*mIsGuardNoPursuit_s)
            mIsPursuitBlocked = true;
        else
            mIsPursuitBlocked = attack && !(attack->mFlags & 1) && !(attack->mFlags & 2);
    }

    SeqTwoAction::calc_();
}

void SeqPursuit::leave_() {
    SeqTwoAction::leave_();
}

void SeqPursuit::loadParams_() {
    SeqTwoAction::loadParams_();
    getStaticParam(&mPursuitPer_s, "PursuitPer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mPursuitDist_s, "PursuitDist");
    getStaticParam(&mIsEndPursuit_s, "IsEndPursuit");
    getStaticParam(&mIsGuardNoPursuit_s, "IsGuardNoPursuit");
}

bool SeqPursuit::shouldFinish() const {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        return isCurrentChild("先行動");
    return false;
}

bool SeqPursuit::shouldChangeToSecondAction() const {
    auto* child = getCurrentChild();
    if (!child->isChangeable() && !(*mIsEndPursuit_s && (child->isFinished() || child->isFailed())))
        return false;

    if (!mShouldPursue || mIsPursuitBlocked)
        return false;

    const f32 actor_x = mActor->getMtx().m[0][3];
    const f32 actor_z = mActor->getMtx().m[2][3];
    const sead::Vector3f* target_pos = getEnemyTargetPos(mActor);
    const f32 dx = actor_x - target_pos->x;
    const f32 dz = actor_z - target_pos->z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);
    return dist <= *mPursuitDist_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
}

}  // namespace uking::ai
