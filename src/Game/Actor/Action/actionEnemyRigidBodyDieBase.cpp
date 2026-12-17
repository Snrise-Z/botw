#include "Game/Actor/Action/actionEnemyRigidBodyDieBase.h"

#include <math/seadBoundBox.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actDropData.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

EnemyRigidBodyDieBase::EnemyRigidBodyDieBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EnemyRigidBodyDieBase::~EnemyRigidBodyDieBase() = default;

bool EnemyRigidBodyDieBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the compiler reorders the null checks and reloads the actor and rigid body from
// memory instead of keeping them in registers; the behavior is the same.
void EnemyRigidBodyDieBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor());
    auto* instance_set = enemy ? enemy->getPhysics() : nullptr;
    auto* body = enemy ? enemy->getMainBody() : nullptr;
    if (!enemy || !instance_set || !body) {
        setFailed();
        return;
    }

    if (auto* drop_data = sead::DynamicCast<uking::act::DropData>(enemy->getDropData())) {
        drop_data->mFlags.set(uking::act::DropData::ForceDropPos);
        if (auto* main_body = enemy->getMainBody()) {
            sead::BoundBox3f aabb;
            main_body->getAabbInWorld(&aabb);
            *mForceSetDropPos_a = aabb.getCenter();
        } else {
            *mForceSetDropPos_a = enemy->getMtx().getTranslation();
        }
    }

    enemy->mInterestTargetFlags.setBit(11);

    if (auto* cc = enemy->getCharacterController()) {
        if (cc->isRigidBodyAddedToWorld())
            cc->removeFromWorld();
    }

    if (!body->isAddedToWorld())
        body->addToWorld();
    instance_set->setMtxDirty();
    body->setTransform(enemy->getMtx(), ksys::phys::PropagateToLinkedMotions(true));

    sead::Vector3f velocity;
    sead::Vector3f angular_velocity;
    calcDieVelocities(&velocity, &angular_velocity);
    body->setLinearVelocity(velocity);
    body->setAngularVelocity(angular_velocity);
    body->changeMotionType(ksys::phys::MotionType::Dynamic);
    body->setContactLayer(ksys::phys::ContactLayer::EntityNPC);
}

void EnemyRigidBodyDieBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void EnemyRigidBodyDieBase::loadParams_() {
    getAITreeVariable(&mForceSetDropPos_a, "ForceSetDropPos");
}

void EnemyRigidBodyDieBase::calc_() {
    auto* body = getActor()->getMainBody();
    if (!body)
        return;

    sead::BoundBox3f aabb;
    body->getAabbInWorld(&aabb);
    *mForceSetDropPos_a = aabb.getCenter();
}

void EnemyRigidBodyDieBase::calcDieVelocities(sead::Vector3f* vel, sead::Vector3f* angVel) const {
    const auto* actor = getActor();
    *vel = actor->getVelocity() * 30.0f;
    *angVel = actor->getAngVelocity() * 30.0f;
}

}  // namespace uking::action
