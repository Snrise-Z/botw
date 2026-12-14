#include "Game/Actor/AI/aiAnimalRushAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

AnimalRushAttack::AnimalRushAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AnimalRushAttack::~AnimalRushAttack() = default;

bool AnimalRushAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AnimalRushAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    mActor->getNavMeshCharacter();
    if (!cc) {
        setFailed();
        return;
    }

    if (!isRushPathClear(true))
        setFailed();

    const s32 time = *mUpdateTargetPosTime_s;
    if (time < 0)
        mUpdateTargetPosTimer.reset(1.0f, 0.0f);
    else
        mUpdateTargetPosTimer.reset(static_cast<f32>(time));

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mRushPos, "TargetPos", -1);
    changeChild("突進", &pack);
}

// NON_MATCHING: pure codegen difference. This compiler folds the two "mRushPos = ..." copies into
// one shared copy that materialises scratch pointers, which needs an extra callee-saved register
// and a slightly larger stack frame. It also assigns the two horizontal direction components to
// swapped floating-point temporaries and schedules the vector multiply-add in a different order.
// The control flow and the values that are computed and stored are identical.
bool AnimalRushAttack::isRushPathClear(bool force) {
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    sead::Vector3f dir;
    dir.set(mTargetPos_d->x - actor_pos.x, 0.0f, mTargetPos_d->z - actor_pos.z);
    dir.normalize();

    sead::Vector3f start;
    start.setScaleAdd(*mAttackPosOffsetLength_s, dir, *mTargetPos_d);

    sead::Vector3f hit;
    if (uking::act::checkNavMeshLineOfSightFromActorToPosMaybe(-1.0f, -1.0f, mActor, start, &hit,
                                                               -1)) {
        mRushPos = start;
        return true;
    }

    const bool is_clear = !(ksys::util::sqXZDistance(actor_pos, hit) <
                            ksys::util::sqXZDistance(actor_pos, *mTargetPos_d));
    if (is_clear || force)
        mRushPos = hit;
    return is_clear;
}

void AnimalRushAttack::calc_() {
    if (isFinished() || isFailed())
        return;

    if (!(mUpdateTargetPosTimer.value <= sead::Mathf::epsilon())) {
        isRushPathClear(false);
        getCurrentChild()->setDynamicParam(mRushPos, "TargetPos");
        mUpdateTargetPosTimer.update();
    }

    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (getCurrentChild()->isFinished())
            setFinished();
        else
            setFailed();
    } else {
        child->isChangeable();
    }
}

void AnimalRushAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AnimalRushAttack::loadParams_() {
    getStaticParam(&mUpdateTargetPosTime_s, "UpdateTargetPosTime");
    getStaticParam(&mAttackPosOffsetLength_s, "AttackPosOffsetLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnimalRushAttack::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool AnimalRushAttack::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
