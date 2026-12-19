#include "Game/Actor/Action/actionDamageTurnByWeakPoint.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

DamageTurnByWeakPoint::DamageTurnByWeakPoint(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DamageTurnByWeakPoint::~DamageTurnByWeakPoint() = default;

bool DamageTurnByWeakPoint::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: this compiler pairs the three stores of the position copied from the enemy into
// a single pair store; the values stored are identical.
void DamageTurnByWeakPoint::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        mWeakPointPos = enemy->mInterestTargetMtx.getTranslation();

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    act::getActorRotationMatrix(&mRotationMtx, mActor);
}

void DamageTurnByWeakPoint::leave_() {
    ksys::act::ai::Action::leave_();
}

void DamageTurnByWeakPoint::loadParams_() {
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

// NON_MATCHING: the compiler schedules the gravity scaling and reads the ratio parameter at a
// different point; the calls, conditions and values are identical.
void DamageTurnByWeakPoint::calc_() {
    if (ai::checkASHoldEventActive(mActor, 0x29, nullptr, false, false))
        turnTowardsWeakPoint();
    else
        act::reduceAngularVelocityByRatio(mActor, *mAngReduceRatio_s);

    sead::Vector3f gravity;
    act::getActorGravity(&gravity, mActor);
    gravity *= 0.0011111111f;
    act::dampHorizontalLinearVelocity(mActor, gravity, *mPosReduceRatio_s);

    if (isFinishedAS(0, 0))
        setFinished();
}

// NON_MATCHING: the compiler keeps the direction vector in registers instead of materialising it
// on the stack; the arithmetic and the calls are identical.
void DamageTurnByWeakPoint::turnTowardsWeakPoint() {
    sead::Vector3f dir = mWeakPointPos - mActor->getMtx().getTranslation();
    dir.normalize();

    act::getActorRotationMatrix(&mRotationMtx, mActor);
    act::rotateMtx33TowardsDirAtSpeed(&mRotationMtx, dir, sead::Vector3f::ey, true, *mTurnSpeed_s);
    act::setActorRotationMatrix(&mRotationMtx, mActor);
}

}  // namespace uking::action
