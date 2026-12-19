#include "Game/Actor/Action/actionEnemyRigidBodyDie.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

EnemyRigidBodyDie::EnemyRigidBodyDie(const InitArg& arg) : EnemyRigidBodyDieBase(arg) {}

// Empty asm barrier: it stops the compiler from proving the destructor trivial and folding it
// away, keeping the vtable pointer store that the original destructor performs.
EnemyRigidBodyDie::~EnemyRigidBodyDie() {
    asm("");
}

bool EnemyRigidBodyDie::init_(sead::Heap* heap) {
    return EnemyRigidBodyDieBase::init_(heap);
}

void EnemyRigidBodyDie::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRigidBodyDieBase::enter_(params);

    if (!mASName_s.isEmpty())
        playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

void EnemyRigidBodyDie::leave_() {
    EnemyRigidBodyDieBase::leave_();
}

void EnemyRigidBodyDie::loadParams_() {
    EnemyRigidBodyDieBase::loadParams_();
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mASName_s, "ASName");
}

void EnemyRigidBodyDie::calc_() {
    EnemyRigidBodyDieBase::calc_();
    if (isFinishedAS(0, 0))
        setFinished();
}

// NON_MATCHING: only register allocation differs. The compiler keeps the actor pointer in a
// callee-saved register across the damage manager calls instead of reloading it, and spills the
// normalized gravity direction to the stack instead of keeping it in callee-saved floating-point
// registers; the damage direction, both velocities and every call are otherwise the same.
void EnemyRigidBodyDie::calcDieVelocities(sead::Vector3f* vel, sead::Vector3f* angVel) const {
    auto* actor = getActor();
    if (!actor->getDamageMgr()) {
        EnemyRigidBodyDieBase::calcDieVelocities(vel, angVel);
        return;
    }

    sead::Vector3f gravity_dir;
    uking::act::getActorGravity(&gravity_dir, actor);
    gravity_dir *= 0.0011111111f;
    gravity_dir.normalize();

    sead::Vector3f damage_dir(0.0f, 0.0f, 1.0f);
    uking::ai::getDamageImpactDir(&damage_dir, actor, uking::act::getDamageMgrDerived(actor));

    *vel = (damage_dir * *mSpeed_s - gravity_dir * *mRiseSpeed_s) * 30.0f;
    *angVel = actor->getAngVelocity() * 30.0f;
}

}  // namespace uking::action
