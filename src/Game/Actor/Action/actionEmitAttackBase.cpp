#include "Game/Actor/Action/actionEmitAttackBase.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

EmitAttackBase::EmitAttackBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EmitAttackBase::~EmitAttackBase() = default;

bool EmitAttackBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EmitAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void EmitAttackBase::leave_() {
    auto* actor = mActor;
    uking::act::setAtkBodiesNoHit(actor, nullptr);
    uking::act::removeAtkRigidBodiesFromWorld(actor);
}

void EmitAttackBase::loadParams_() {
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mAttackMinPower_s, "AttackMinPower");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
    getMapUnitParam(&mRange_m, "Range");
    getMapUnitParam(&mRigidBodyName_m, "RigidBodyName");
}

void EmitAttackBase::calc_() {
    ksys::act::ai::Action::calc_();
}

f32 EmitAttackBase::getRange() {
    return *mRange_m;
}

u32 EmitAttackBase::getAttackType() {
    return 0x2000;
}

u32 EmitAttackBase::getAttackAttr() {
    switch (*mAttackIntensity_s) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 4;
    default:
        return 0;
    }
}

s32 EmitAttackBase::getAttackPower() {
    return *mAttackPower_m;
}

s32 EmitAttackBase::getAttackPowerForPlayer() {
    return *mAttackPowerForPlayer_m;
}

s32 EmitAttackBase::getAttackDirType() {
    return -1;
}

ksys::phys::RigidBody* EmitAttackBase::findAtkPhysicsBody() {
    return mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), mRigidBodyName_m.cstr());
}

}  // namespace uking::action
