#include "Game/Actor/Action/actionForkLynelBreathShoot.h"

#include "Game/Actor/actVacuumShoot.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

ForkLynelBreathShoot::ForkLynelBreathShoot(const InitArg& arg) : ForkVacuumShootToTarget(arg) {}

ForkLynelBreathShoot::~ForkLynelBreathShoot() = default;

bool ForkLynelBreathShoot::init_(sead::Heap* heap) {
    return ForkVacuumShootToTarget::init_(heap);
}

void ForkLynelBreathShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkVacuumShootToTarget::enter_(params);
}

void ForkLynelBreathShoot::leave_() {
    ForkVacuumShootToTarget::leave_();
}

void ForkLynelBreathShoot::loadParams_() {
    ForkVacuumShootToTarget::loadParams_();
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mShootDir_s, "ShootDir");
}

void ForkLynelBreathShoot::calc_() {
    ForkVacuumShootToTarget::calc_();
}

// NON_MATCHING: the matrix-vector product that transforms the local center of mass is scheduled
// differently; the multiply and add operations are interleaved in a different order.
void ForkLynelBreathShoot::shootBullet() {
    ksys::act::Actor* actor = mActor;
    ksys::act::ActorParts* parts = actor->getPartsActorList();
    if (!parts)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::BaseProcLink& link =
        ksys::act::getActorPartsActor(parts, mVacuumShoot.mActorPartsName);
    ksys::act::acquireActor(&link, &accessor);
    if (!accessor.hasProc())
        return;
    if (!accessor.isStateSleep())
        return;

    uking::act::setBulletScaleTime(&accessor, actor, static_cast<f32>(*mEnlargeTime_s));
    uking::act::setBulletRange(&accessor, actor, *mRange_s);

    const f32 attack_power =
        static_cast<f32>(actor->getParam()->getRes().mGParamList->getAttack()->mPower.ref()) *
        *mAttackRatio_s;
    uking::act::setBulletAttackPower(&accessor, static_cast<s32>(attack_power), actor);

    sead::Matrix34f mtx;
    sead::Vector3f velocity;
    sead::Vector3f angular_velocity;
    uking::act::calcVacuumShootWithPrediction(&mVacuumShoot, &mtx, &velocity, &angular_velocity,
                                              false, mShootDir_s, 0.0f);

    if (ksys::phys::CharacterController* cc = mActor->getCharacterController()) {
        sead::Vector3f start;
        cc->getRigidBodyCenterOfMassInLocal(&start);
        sead::Matrix34f body_mtx;
        cc->getRigidBodyTransform(&body_mtx);
        start = body_mtx * start;

        sead::Vector3f end = mtx.getTranslation();
        sead::Vector3f hit;
        if (uking::act::rayCastSimple(&start, &end, &hit, nullptr, nullptr, 0.0f))
            mtx.setTranslation(start + (hit - start) * 0.9f);
    }

    sead::Vector3f scale(*mBreathSize_s, *mBreathSize_s, *mBreathSize_s);
    accessor.setProperties(mtx, &velocity, &angular_velocity, &scale, false, 0, -1);
}

}  // namespace uking::action
