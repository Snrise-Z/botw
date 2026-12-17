#include "Game/Actor/Action/actionEitherSideExplode.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

EitherSideExplode::EitherSideExplode(const InitArg& arg) : Explode(arg) {}

EitherSideExplode::~EitherSideExplode() = default;

bool EitherSideExplode::init_(sead::Heap* heap) {
    return Explode::init_(heap);
}

void EitherSideExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    Explode::enter_(params);
}

void EitherSideExplode::leave_() {
    Explode::leave_();
}

void EitherSideExplode::loadParams_() {
    Explode::loadParams_();
    getDynamicParam(&mIsPlayerAttack_d, "IsPlayerAttack");
}

void EitherSideExplode::calc_() {
    Explode::calc_();
}

ksys::phys::SphereRigidBody* EitherSideExplode::findExplodeBody() {
    auto* body_group = mActor->getPhysics()->findBodyGroupByName(uking::act::getStr_Atk());
    if (!body_group)
        return nullptr;

    if (*mIsPlayerAttack_d) {
        return sead::DynamicCast<ksys::phys::SphereRigidBody>(
            body_group->findBodyByHavokName("AtkPlayerExplode"));
    }

    return sead::DynamicCast<ksys::phys::SphereRigidBody>(
        body_group->findBodyByHavokName("AtkEnemyExplode"));
}

}  // namespace uking::action
