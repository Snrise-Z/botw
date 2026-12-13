#include "Game/Actor/AI/aiLargeCannonRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LargeCannonRoot::LargeCannonRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool LargeCannonRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LargeCannonRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("待機");
    mIsLostPlayer = true;
}

void LargeCannonRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LargeCannonRoot::loadParams_() {
    getStaticParam(&mSearchMaxDist_s, "SearchMaxDist");
    getStaticParam(&mSearchMinDist_s, "SearchMinDist");
    getStaticParam(&mSearchDistMargin_s, "SearchDistMargin");
}

bool LargeCannonRoot::handleMessage_(const ksys::Message& message) {
    return false;
}

void LargeCannonRoot::calc_() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    if (s32* life = mActor->getLife(); life && *life == 0) {
        changeChild("死亡");
        return;
    }

    if (shouldSkipCalc())
        return;

    if (child->isChangeable()) {
        if (isPlayerInAttackRange())
            changeToAttack();
        else
            onPlayerOutOfRange();
    } else if (isAttacking()) {
        changeToWaitOnChildEnd();
    }

    child->setDynamicParam(mIsLostPlayer, "IsLostPlayer");
    child->setDynamicParam(mTargetPos, "TargetPos");
}

bool LargeCannonRoot::shouldSkipCalc() {
    return false;
}

// NON_MATCHING: only a codegen difference: the minimum-distance pointer is held in a different
// scratch register. The two range checks and everything else are emitted identically.
bool LargeCannonRoot::isPlayerInAttackRange() {
    const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
    const sead::Vector3f& actor_pos = mActor->getMtx().getTranslation();

    const f32 dx = player_pos.x - actor_pos.x;
    const f32 dz = player_pos.z - actor_pos.z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    f32 max_dist = getSearchMaxDist();
    if (isCurrentChild("攻撃"))
        max_dist += *mSearchDistMargin_s;

    mIsPlayerInAttackRange = (dist <= max_dist) & (*mSearchMinDist_s <= dist);
    return mIsPlayerInAttackRange;
}

void LargeCannonRoot::changeToAttack() {
    if (isCurrentChild("攻撃"))
        return;

    mIsLostPlayer = false;

    ksys::act::ai::InlineParamPack pack;
    pack.addBool(false, "IsLostPlayer", -1);
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("攻撃", &pack);
}

void LargeCannonRoot::onPlayerOutOfRange() {
    changeToWait();
}

void LargeCannonRoot::changeToWaitOnChildEnd() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        changeToWait();
}

bool LargeCannonRoot::isAttacking() {
    return isCurrentChild("攻撃");
}

void LargeCannonRoot::changeToWait() {
    mIsLostPlayer = true;
    changeChild("待機");
}

f32 LargeCannonRoot::getSearchMaxDist() {
    return *mSearchMaxDist_s;
}

}  // namespace uking::ai
