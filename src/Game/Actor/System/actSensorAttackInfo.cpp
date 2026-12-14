#include "Game/Actor/System/actSensorAttackInfo.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/System/actAtkSensor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyAccessor.h"

namespace uking::act {

SensorAttackInfo::SensorAttackInfo() = default;
SensorAttackInfo::~SensorAttackInfo() = default;

bool SensorAttackInfo::hasAttackType(u32 type) const {
    return (mAttackType & type) != 0;
}

bool SensorAttackInfo::hasAttackAttr(u32 attr) const {
    return (mAttackAttr & attr) != 0;
}

// NON_MATCHING: the two rigid body pointers end up in different callee-saved registers and one
// adjacent vector store is not merged into a store pair; the logic and size are the same.
void SensorAttackInfo::initFromHit(const sead::Vector3f& hit_position,
                                   const sead::Vector3f& direction,
                                   const ksys::phys::MaterialMask& attacker_material_mask,
                                   const ksys::phys::MaterialMask& target_material_mask,
                                   ksys::phys::RigidBody* attacker_body,
                                   ksys::phys::RigidBody* target_body, AtkSensor* attacker_sensor,
                                   AtkSensor* target_sensor) {
    ksys::act::ActorLinkConstDataAccess accessor;
    attacker_sensor->acquireActor(&accessor);
    accessor.linkAcquireImmediately(&mDamageSourceLink);

    if (!accessor.isWeaponProfile()) {
        mMtx = accessor.getActorMtx();
        accessor.linkAcquireImmediately(&mAttackerLink);
    } else {
        ksys::act::ActorLinkConstDataAccess holder;
        holder.acquireActor(accessor);

        ksys::act::ActorLinkConstDataAccess parent;
        if (!ksys::act::acc::acquireParentActor(holder, &parent)) {
            mMtx = accessor.getActorMtx();
            accessor.linkAcquireImmediately(&mAttackerLink);
        } else {
            mMtx = parent.getActorMtx();
            parent.linkAcquireImmediately(&mAttackerLink);
        }
    }

    mElementIndex =
        ksys::act::acc::getChemicalElementIndex(accessor, attacker_body->getHkBodyName());
    mDirType = attacker_sensor->mDirType;

    const sead::Vector3f neg_direction = -direction;
    initHitWithGuard(hit_position, neg_direction, attacker_material_mask, target_material_mask,
                     target_sensor, attacker_sensor);

    if ((target_sensor->mAttackAttr & attacker_sensor->mAttackAttrMask) != 0) {
        if ((target_sensor->mAttackAttr & 1) != 0 && attacker_sensor->mPlayerDamage >= 0) {
            mDamage = attacker_sensor->mPlayerDamage;
        } else {
            mDamage = attacker_sensor->mDamage;
        }
    } else {
        mDamage = 0;
        mFlags |= 2;
    }

    mShieldBreakPower = attacker_sensor->mShieldBreakPower;
    mAttackType = attacker_sensor->mAttackType;
    mAttackAttr = attacker_sensor->mAttackAttr;

    attacker_body->getRigidBodyAccessor().getLinearVelocity(&mLinearVelocity);

    const f32 power_reduce = attacker_sensor->mPowerReduce;
    const s32 attack_power = attacker_sensor->mAttackPower;

    sead::Vector3f target_body_position;
    target_body->getRigidBodyAccessor().getPosition(&target_body_position);

    f32 power_scale;
    if (power_reduce == 0.0f) {
        power_scale = 1.0f;
    } else {
        power_scale =
            sead::Mathf::pow((mPosition - target_body_position).length(), power_reduce) + 1.0f;
    }

    power_scale = static_cast<f32>(attack_power) / power_scale;

    mAttackVelocity = mNormal * power_scale;

    mImpact = attacker_sensor->mImpact;
    if (attacker_sensor->mForceGuard != 0)
        mFlags |= 1;

    mContactLayer = attacker_body->getContactLayer();

    // Whether the attack type requires the hit direction to be calculated.
    if (!hasAttackType(1 << 14) &&
        target_material_mask.getMaterial() != ksys::phys::Material::Barrier) {
        calcAttackHitSpinDir(this, attacker_body);
    } else {
        mDir = direction;
    }

    mTargetBody = target_body;
    mAttackerBody = attacker_body;
    mFieldB8 = attacker_sensor->mMinDamage;
}

}  // namespace uking::act
