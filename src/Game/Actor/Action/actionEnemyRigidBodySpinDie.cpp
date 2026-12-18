#include "Game/Actor/Action/actionEnemyRigidBodySpinDie.h"

#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

EnemyRigidBodySpinDie::EnemyRigidBodySpinDie(const InitArg& arg) : EnemyRigidBodyDieBase(arg) {}

EnemyRigidBodySpinDie::~EnemyRigidBodySpinDie() = default;

bool EnemyRigidBodySpinDie::init_(sead::Heap* heap) {
    return EnemyRigidBodyDieBase::init_(heap);
}

void EnemyRigidBodySpinDie::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRigidBodyDieBase::enter_(params);
}

void EnemyRigidBodySpinDie::leave_() {
    EnemyRigidBodyDieBase::leave_();
}

void EnemyRigidBodySpinDie::loadParams_() {
    EnemyRigidBodyDieBase::loadParams_();
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mIsFinishedByBgHit_s, "IsFinishedByBgHit");
    getStaticParam(&mASName_s, "ASName");
}

void EnemyRigidBodySpinDie::calc_() {
    EnemyRigidBodyDieBase::calc_();
}

bool EnemyRigidBodySpinDie::RigidBodyFilter::invoke(ksys::phys::RigidBody* body,
                                                    ksys::phys::RigidBody* candidate) {
    switch (candidate->getContactLayer().value()) {
    case ksys::phys::ContactLayer::EntityObject:
    case ksys::phys::ContactLayer::EntityGroundObject:
    case ksys::phys::ContactLayer::EntityGround:
    case ksys::phys::ContactLayer::EntityGroundSmooth:
    case ksys::phys::ContactLayer::EntityGroundRough:
        return true;
    default:
        return false;
    }
}

}  // namespace uking::action
