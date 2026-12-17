#include "Game/Actor/AI/aiEnemyCutRope.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyCutRope::EnemyCutRope(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyCutRope::~EnemyCutRope() = default;

bool EnemyCutRope::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the actor pointer and the cut distance are loaded in the opposite order
// (instruction scheduling). The size and all logic match.
void EnemyCutRope::enter_(ksys::act::ai::InlineParamPack* params) {
    mCutCount = 3;
    if (isRopeWithinCutRange()) {
        changeToCut();
        return;
    }

    sead::Vector3f target_pos;
    auto* actor = getActor();
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        target_pos = ksys::act::acc::x::getHungPointPos(accessor, !*mCutFlyAttack_s ? 1.0f : 0.7f);
    }

    const f32 distance = (actor->getMtx().getTranslation() - target_pos).length();
    if (distance >= *mCutDist_s + uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s))
        changeToApproachChild();
    else
        changeToSpin();
}

// NON_MATCHING: the actor pointer and the cut distance are loaded in the opposite order
// (instruction scheduling). The size and all logic match.
bool EnemyCutRope::isRopeWithinCutRange() {
    auto* actor = getActor();

    sead::Vector3f target_pos;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        target_pos = ksys::act::acc::x::getHungPointPos(accessor, !*mCutFlyAttack_s ? 1.0f : 0.7f);
    }

    sead::Vector3f dir = target_pos - actor->getMtx().getTranslation();
    const f32 distance = dir.normalize();
    dir.y = 0.0f;
    dir.normalize();
    if (distance >= *mCutDist_s + uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s))
        return false;

    return dir.dot(actor->getMtx().getBase(2)) >= sead::Mathf::cos(*mCutAngle_s);
}

// NON_MATCHING: the cut-fly ratio is computed with a condition-select instead of a branch
// (if-conversion), and one stack address is materialized earlier (instruction scheduling).
void EnemyCutRope::changeToCut() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(ksys::act::acc::x::getHungPointPos(accessor, !*mCutFlyAttack_s ? 1.0f : 0.7f),
                   "TargetPos", -1);
    changeChild("カット", &params);
}

// NON_MATCHING: the cut-fly ratio is computed with a condition-select instead of a branch
// (if-conversion), and one stack address is materialized earlier (instruction scheduling).
void EnemyCutRope::changeToSpin() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(ksys::act::acc::x::getHungPointPos(accessor, !*mCutFlyAttack_s ? 1.0f : 0.7f),
                   "TargetPos", -1);
    changeChild("回転", &params);
}

void EnemyCutRope::changeToApproachChild() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(ksys::act::acc::x::getHungPointPos(accessor, 1.0f), "TargetPos", -1);
    changeChild("接近", &params);
}

// NON_MATCHING: the cut-fly ratio is computed with a condition-select instead of a branch
// and the key string's vtable is kept in different registers (if-conversion and register
// allocation). The control flow and all calls are identical.
void EnemyCutRope::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("接近")) {
            if (isRopeWithinCutRange())
                changeToCut();
            else if (isFinished())
                changeToSpin();
            else
                setFailed();
        } else {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(mTargetActor_d, &accessor);
            if (ksys::act::acc::x::isHungPointCutOff(accessor)) {
                setFinished();
            } else if (!isRopeWithinCutRange()) {
                setFailed();
            } else {
                if (isCurrentChild("カット")) {
                    if (mCutCount <= 0) {
                        setFailed();
                        return;
                    }
                    --mCutCount;
                }
                changeToCut();
            }
        }
    } else if (child->isChangeable() && isCurrentChild("接近") && isRopeWithinCutRange()) {
        changeToCut();
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    sead::Vector3f target_pos;
    if (isCurrentChild("接近"))
        target_pos = ksys::act::acc::x::getHungPointPos(accessor, 1.0f);
    else
        target_pos = ksys::act::acc::x::getHungPointPos(accessor, *mCutFlyAttack_s ? 0.5f : 1.0f);

    child->setDynamicParam(target_pos, "TargetPos");
}

void EnemyCutRope::leave_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
}

void EnemyCutRope::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCutDist_s, "CutDist");
    getStaticParam(&mCutAngle_s, "CutAngle");
    getStaticParam(&mCutFlyAttack_s, "CutFlyAttack");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mCommanderID_d, "CommanderID");
}

}  // namespace uking::ai
