#include "Game/Actor/System/actHitInfoBaseMaybe.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actBeamBase.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actCombatActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

HitInfoBaseMaybe::HitInfoBaseMaybe() {}

void HitInfoBaseMaybe::resetFlags() {
    mFlags = 0;
}

HitInfoBaseMaybe& HitInfoBaseMaybe::operator=(HitInfoBaseMaybe& other) {
    mFlags = other.mFlags;
    mPosition = other.mPosition;
    mNormal = other.mNormal;
    mAttackerMaterialMask = other.mAttackerMaterialMask;
    mTargetMaterialMask = other.mTargetMaterialMask;
    return *this;
}

// NON_MATCHING: the original also emits a lazy initialisation of the DynamicActor runtime type
// information for a derived-type check that the compiler folds away, so our function and its
// stack frame are slightly smaller. The computed values, calls and resulting flags are identical.
void HitInfoBaseMaybe::initHitWithGuard(const sead::Vector3f& position,
                                        const sead::Vector3f& normal,
                                        const ksys::phys::MaterialMask& attacker_material_mask,
                                        const ksys::phys::MaterialMask& target_material_mask,
                                        ksys::act::PhysicsUserTag* target_sensor,
                                        AtkSensor* attacker_sensor) {
    mPosition = position;
    mNormal = normal;
    mAttackerMaterialMask = attacker_material_mask;
    mTargetMaterialMask = target_material_mask;

    if (!target_sensor)
        return;

    ksys::act::ActorLinkConstDataAccess target_accessor;
    target_sensor->acquireActor(&target_accessor);

    // Only combat actors and NPCs that can guard with a shield are able to guard a hit.
    if (!CombatActor::isCombatActor(target_accessor)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        target_sensor->acquireActor(&accessor);
        if (accessor.isNPCProfile() && accNpcCanGuardWithShield(accessor))
            mFlags |= 1;
        return;
    }

    const sead::Vector3f target_position = target_accessor.getActorMtx().getTranslation();

    // Direction from the target actor to the hit, projected onto the plane that is perpendicular
    // to gravity. The resulting direction is used for the guard angle check below.
    sead::Vector3f hit_direction = mPosition;
    hit_direction -= target_position;
    hit_direction.normalize();

    sead::Vector3f gravity;
    ksys::act::acc::getGravity(target_accessor, &gravity);
    gravity.normalize();

    sead::Vector3f projected;
    ksys::util::projectOnPlane(&projected, hit_direction, gravity);
    projected.normalize();

    if (attacker_sensor) {
        // Determine which way the attack came from: for weapons the direction is derived from
        // the actor holding the weapon, for bullets from their velocity and otherwise from the
        // attacker's predicted position.
        {
            ksys::act::ActorLinkConstDataAccess attacker_accessor;
            attacker_sensor->acquireActor(&attacker_accessor);

            if (attacker_accessor.isWeaponProfile()) {
                ksys::act::ActorLinkConstDataAccess parent_accessor;
                if (ksys::act::acc::acquireParentActor(attacker_accessor, &parent_accessor)) {
                    sead::Vector3f parent_direction =
                        parent_accessor.getActorMtx().getTranslation() - target_position;
                    parent_direction.normalize();
                    if (projected.dot(parent_direction) < 0.0f)
                        projected = -projected;
                }
            } else {
                ksys::act::ActorLinkConstDataAccess holder_accessor;
                attacker_sensor->acquireActor(&holder_accessor);
                if (holder_accessor.isDerivedFrom<uking::act::Bullet>()) {
                    projected = -ksys::act::acc::getVelocity(holder_accessor);
                    projected.normalize();
                } else {
                    // The original keeps a second, never-acquired accessor alive for the whole
                    // prediction; it is likely all that is left of the dynamic-actor check that
                    // the compiler folded away.
                    ksys::act::ActorLinkConstDataAccess dynamic_accessor;
                    ksys::act::ActorLinkConstDataAccess fallback_accessor;
                    attacker_sensor->acquireActor(&fallback_accessor);
                    sead::Vector3f fallback_direction =
                        fallback_accessor.getActorMtx().getTranslation() -
                        ksys::act::acc::getVelocity(fallback_accessor) - target_position;
                    fallback_direction.normalize();
                    if (projected.dot(fallback_direction) < 0.0f)
                        projected = -projected;
                }
            }
        }

        // Bit 3 marks attacks that always ignore guards; bit 15 marks attacks that are always
        // guarded without the attacker having to be within the guardable angle.
        if ((attacker_sensor->mAttackAttr & (1 << 3)) == 0) {
            if ((attacker_sensor->mAttackAttr & (1 << 15)) != 0) {
                if (!CombatActor::isGuard(target_accessor))
                    return;
                mFlags |= 1;
            } else {
                const sead::Vector3f forward = target_accessor.getActorMtx().getBase(2);
                const f32 angle = CombatActor::getGuardableAngle(target_accessor);
                if (forward.dot(projected) < sead::Mathf::cos(angle))
                    return;

                if (CombatActor::isGuardJust(target_accessor)) {
                    mFlags |= 2;
                } else if (CombatActor::isGuard(target_accessor)) {
                    mFlags |= 1;
                } else {
                    return;
                }
            }

            // A beam that is at least as strong as the target's mirror level is reflected.
            ksys::act::ActorLinkConstDataAccess mirror_accessor;
            attacker_sensor->acquireActor(&mirror_accessor);
            if (mirror_accessor.hasProc() && CombatActor::getMirrorLevel(target_accessor) >=
                                                 BeamBase::getBeamLevel(mirror_accessor))
                mFlags |= 8;
        }
    }
}

}  // namespace uking::act
