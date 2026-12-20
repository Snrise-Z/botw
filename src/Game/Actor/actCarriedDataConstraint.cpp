#include "Game/Actor/actCarriedDataConstraint.h"

#include <math/seadBoundBox.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actCarriedUtils.h"
#include "Game/Actor/actHeldState.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/Constraint/physFixedCs.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLiftable.h"

namespace uking::act {

namespace {

/// Attribute flags of the chemical materials whose bodies have their inertia and center of mass
/// recomputed once the carrier stops carrying the actor.
constexpr u32 cRebuildInertiaMaterialAttributes = (1 << 19) | (1 << 6);

}  // namespace

/// Inertia that is large enough to keep the carried actor's body from rotating while the
/// constraint changes its mass.
const sead::Vector3f CarriedDataConstraint::cBodyInertia(1000.0f, 1000.0f, 1000.0f);

CarriedDataConstraint::CarriedDataConstraint(ksys::act::Actor* actor) : CarriedData(actor) {}

bool CarriedDataConstraint::init(sead::Heap* heap) {
    mConstraint = ksys::phys::FixedCs::make(heap);
    return mConstraint != nullptr;
}

void CarriedDataConstraint::destroyConstraint() {
    if (mConstraint) {
        ksys::phys::Constraint::destroy(mConstraint);
        mConstraint = nullptr;
    }
}

void CarriedDataConstraint::saveMassAndInertia() {
    auto* actor = mActor;
    if (!actor)
        return;

    mSavedMass = actor->getMass();

    const f32 scale = actor->getScale().x;
    auto* held_state = actor->getHeldState();
    if (scale != 1.0f) {
        // Havok does not apply the actor scale to the mass of a rigid body, so divide the mass by
        // the cube of the scale to get the mass the actor would have at its original size. The
        // original computes this in double precision.
        const f64 scale_d = scale;
        if (!held_state) {
            mSavedMass = static_cast<f32>(mSavedMass / (scale_d * scale_d * scale_d));
        } else if (held_state->mUnscaledMass > 0.0f) {
            mSavedMass = held_state->mUnscaledMass;
        } else {
            mSavedMass = static_cast<f32>(mSavedMass / (scale_d * scale_d * scale_d));
            held_state->mUnscaledMass = mSavedMass;
        }
    } else if (held_state && held_state->mUnscaledMass <= 0.0f) {
        held_state->mUnscaledMass = mSavedMass;
    }

    if (actor->getCharacterController())
        return;

    if (auto* body = actor->getMainBody())
        body->getInertiaLocal(&mSavedInertia);
}

void CarriedDataConstraint::updateConstraintMass() {
    f32 factor = 0.25f;
    if (mIsUse2MassConstraintMode && mNoContactFrameCount > 3)
        factor = 0.03f;
    mConstraintMass = factor * mCarrierMass;

    if (sead::Mathf::abs(mConstraintMass - mActor->getMass()) > 1.0f) {
        const f32 constraint_mass = mConstraintMass;
        auto* body = mActor->getMainBody();
        auto* cc = mActor->getCharacterController();
        const f32 mass = sead::Mathf::max(constraint_mass, 0.01f);
        if (cc) {
            cc->setMass(mass);
        } else if (body) {
            body->setMass(mass);
            body->setInertiaLocal(cBodyInertia);
        }
    }
}

void CarriedDataConstraint::setMassFromCarrierMass(f32 mass) {
    mCarrierMass = mass;

    f32 factor = 0.25f;
    if (mIsUse2MassConstraintMode && mNoContactFrameCount > 3)
        factor = 0.03f;
    const f32 constraint_mass = factor * mass;
    mConstraintMass = constraint_mass;

    auto* body = mActor->getMainBody();
    auto* cc = mActor->getCharacterController();
    const f32 body_mass = sead::Mathf::max(constraint_mass, 0.01f);
    if (cc) {
        cc->setMass(body_mass);
    } else if (body) {
        body->setMass(body_mass);
        body->setInertiaLocal(cBodyInertia);
    }
}

void CarriedDataConstraint::restoreMassAndInertia() {
    f32 mass;
    if (mActor && mActor->getScale().x != 1.0f) {
        // Undo the division that saveMassAndInertia applied to the mass.
        const f64 scale_d = mActor->getScale().x;
        mass = static_cast<f32>(mSavedMass * (scale_d * scale_d * scale_d));
    } else {
        mass = mSavedMass;
    }
    mConstraintMass = mass;

    auto* body = mActor->getMainBody();
    auto* cc = mActor->getCharacterController();
    const f32 body_mass = sead::Mathf::max(mass, 0.01f);
    if (cc) {
        cc->setMass(body_mass);
    } else if (body) {
        const sead::Vector3f& inertia = mSavedInertia;
        body->setMass(body_mass);
        body->setInertiaLocal(inertia);
    }

    if (auto* chemical = mActor->getChemicalStuff()) {
        if (chemical->mMaterial->attribute.ref() & cRebuildInertiaMaterialAttributes) {
            auto* main_body = mActor->getMainBody();
            auto* cc = mActor->getCharacterController();
            if (main_body && !cc)
                main_body->resetInertiaAndCenterOfMass();
        }
    }
}

void CarriedDataConstraint::attachConstraintToCarrier(ksys::act::Actor* carrier) {
    if (!carrier || !mActor || !mConstraint)
        return;

    auto* body = getPhysicsMainBodyNullSafe(mActor);
    auto* carrier_body = getPhysicsMainBodyNullSafe(carrier);
    if (!body || !carrier_body)
        return;

    mConstraint->attachBodies(body, carrier_body);
    mConstraint->setInWorldSpace(body->getTransform(), carrier_body->getTransform(),
                                 body->getTransform());
    mConstraint->enable();
}

void CarriedDataConstraint::detachConstraint() {
    if (mConstraint)
        mConstraint->disable();
}

bool CarriedDataConstraint::isConstraintAttached() const {
    return mConstraint && mConstraint->isEnabled();
}

void CarriedDataConstraint::updateConstraintPivot(ksys::phys::RigidBody* body) {
    if (!body)
        return;

    const sead::Matrix34f& mtx = mActor->getMtx();
    mConstraint->setInWorldSpace(mtx, body->getTransform(), mtx);
}

// NON_MATCHING: the build reloads the two horizontal components of the velocity from the stack
// after the front direction call instead of keeping them in callee-saved registers.
void CarriedDataConstraint::syncCharCtrlToLinearVelocity() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    sead::Vector3f velocity;
    cc->getLinearVelocity(&velocity);

    sead::Vector3f dir = velocity;
    dir.normalize();
    setCharacterControllerFrontDir(cc, dir);

    // The controller moves at the horizontal speed of the linear velocity.
    cc->setSpeed(sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z));
    cc->setMtxForRotation(mActor->getMtx());
}

// NON_MATCHING: pure register allocation difference, the z component of the gravity velocity and
// the 1.0f gravity factor end up in each other's callee-saved registers.
void CarriedDataConstraint::updateGravityAndInheritVelocity(ksys::act::Actor* carrier) {
    if (!carrier)
        return;

    auto* actor = mActor;
    auto* cc = carrier->getCharacterController();
    if (!cc) {
        setActorGravityFactor(actor, 1.0f);
        return;
    }

    const sead::Vector3f gravity = cc->getGravityVelocity();
    f32 gravity_factor = cc->getState() == s32(ksys::act::MotionType::InAir) ? 1.0f : 0.0f;

    // While the carrier is not in the air, the carried actor is cut off from gravity. Once the
    // carrier's gravity kicks in again, the actor inherits it as an impulse.
    if (mFlags.isOn(Flag::CarrierNotInAir)) {
        if (gravity.x != 0.0f || gravity.y != 0.0f || gravity.z != 0.0f) {
            mFlags.reset(Flag::CarrierNotInAir);
            applyImpulseToActor(actor, gravity * actor->getMass());
            gravity_factor = 1.0f;
        }
    }

    setActorGravityFactor(actor, gravity_factor);
}

void CarriedDataConstraint::updateSeparationTimer() {
    if (mNoContactFrameCount != 0)
        return;
    if (mFlags.isOn(Flag::CarrierNotCarrying))
        return;

    auto* carrier = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent());
    if (!ksys::act::isPlayerProfile(carrier))
        return;

    f32 delta;
    if (auto* held_state = mActor->getHeldState())
        delta = getCarrierScaledDeltaTimeMaybe(held_state);
    else
        delta = 1.0f;

    if (isBodyDisplacedFromActor())
        mSeparationTimer += delta;
    else
        mSeparationTimer -= delta;

    if (mSeparationTimer >= 15.0f)
        mFlags.set(Flag::CarrierNotCarrying);

    mSeparationTimer = sead::Mathf::clamp(mSeparationTimer, 0.0f, 15.0f);
}

// NON_MATCHING: pure codegen difference, the build pairs the two float stores that initialize the
// default AABB into one store and shares the return blocks that the original keeps separate.
bool CarriedDataConstraint::isBodyDisplacedFromActor() const {
    if (!mConstraint || !mConstraint->isEnabled())
        return false;

    auto* actor = mActor;
    ksys::phys::RigidBody* body;
    if (auto* cc = actor->getCharacterController()) {
        body = cc->getRigidBody();
        if (!body)
            return false;
    } else {
        body = actor->getMainBody();
        if (!body)
            return false;
    }

    const sead::Vector3f& actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f pos;
    body->getPosition(&pos);

    const f32 horizontal_dist = sead::Mathf::sqrt(sead::Mathf::square(pos.x - actor_pos.x) +
                                                  sead::Mathf::square(pos.z - actor_pos.z));

    sead::BoundBox3f aabb;
    body->getAabbInWorld(&aabb);

    const f32 diagonal = sead::Mathf::sqrt(sead::Mathf::square(aabb.getSizeX()) +
                                           sead::Mathf::square(aabb.getSizeY()) +
                                           sead::Mathf::square(aabb.getSizeZ()));
    const f32 height = aabb.getSizeY();
    if (diagonal > 0.0f && height > 0.0f) {
        if (horizontal_dist / diagonal > 0.15f)
            return true;
        if (sead::Mathf::abs(pos.y - actor_pos.y) / height > 0.15f)
            return true;
    }

    return false;
}

void CarriedDataConstraint::reset() {
    CarriedData::reset();
    mIsUse2MassConstraintMode = true;
    mSeparationTimer = 0.0f;

    if (auto* param = mActor->getParam()) {
        if (auto* gparam = param->getRes().mGParamList) {
            if (auto* liftable = gparam->getLiftable())
                mIsUse2MassConstraintMode = liftable->mIsUse2MassConstraintMode.ref();
        }
    }
}

}  // namespace uking::act
