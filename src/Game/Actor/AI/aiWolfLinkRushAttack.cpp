#include "Game/Actor/AI/aiWolfLinkRushAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

WolfLinkRushAttack::WolfLinkRushAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WolfLinkRushAttack::~WolfLinkRushAttack() = default;

bool WolfLinkRushAttack::init_(sead::Heap* heap) {
    mWolfLink = sead::DynamicCast<uking::act::WolfLink>(mActor);
    return mWolfLink != nullptr;
}

void WolfLinkRushAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    mActor->getNavMeshCharacter();
    if (!cc) {
        setFailed();
        return;
    }

    if (!calcRushTargetPos(true))
        setFailed();

    mAllowUpdateTimer.reset(*mAllowUpdateTimerLength_s);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mRushPos, "TargetPos", -1);
    changeChild("突進", &pack);
}

// NON_MATCHING: codegen only. This compiler copies the two adjacent components of the vector one
// component at a time through materialised stack pointers instead of combining them into one wider
// copy, which requires one extra callee-saved register and a slightly larger stack frame. It also
// assigns the two horizontal direction components to swapped floating-point temporaries and
// schedules the vector multiply-add in a different order. The control flow and the values that are
// computed and stored are identical.
bool WolfLinkRushAttack::calcRushTargetPos(bool force) {
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    sead::Vector3f dir;
    dir.set(mTargetPos_d->x - actor_pos.x, 0.0f, mTargetPos_d->z - actor_pos.z);
    dir.normalize();

    // Start the rush a fixed distance before the target so the actor does not run into it.
    sead::Vector3f start;
    start.setScaleAdd(*mAttackPosOffsetLength_s, dir, *mTargetPos_d);

    sead::Vector3f hit;
    if (uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &start, &hit, -1)) {
        mRushPos = start;
        return true;
    }

    if (!force && ksys::util::sqXZDistance(actor_pos, hit) <
                      ksys::util::sqXZDistance(actor_pos, *mTargetPos_d))
        return false;

    mRushPos = hit;
    return true;
}

void WolfLinkRushAttack::calc_() {
    if (isFinished() || isFailed())
        return;

    // Abort to the failure child when the ground in front of Wolf Link is no longer safe.
    if (*mCheckSafeGround_s && !isCurrentChild("失敗") &&
        !uking::act::isNavMeshFrontClear(nullptr, -1.0f, mWolfLink)) {
        changeChild("失敗", nullptr);
        return;
    }

    if (!(mAllowUpdateTimer.value <= sead::Mathf::epsilon())) {
        calcRushTargetPos(false);
        getCurrentChild()->setDynamicParam(mRushPos, "TargetPos");
        mAllowUpdateTimer.update();
    }

    // Report the result once the rush child (or the failure child) has ended.
    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("失敗") && getCurrentChild()->isFinished())
            setFinished();
        else
            setFailed();
    } else {
        child->isChangeable();
    }
}

void WolfLinkRushAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WolfLinkRushAttack::loadParams_() {
    getStaticParam(&mAttackPosOffsetLength_s, "AttackPosOffsetLength");
    getStaticParam(&mAllowUpdateTimerLength_s, "AllowUpdateTimerLength");
    getStaticParam(&mCheckSafeGround_s, "CheckSafeGround");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
