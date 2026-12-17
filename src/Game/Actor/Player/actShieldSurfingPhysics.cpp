#include "Game/Actor/Player/actShieldSurfingPhysics.h"

#include <aal/Settings.h>
#include <aal/SystemAccessor.h>
#include <controller/seadControllerBase.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/Constraint/physBAndSCs.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace {

/// Tuning values used by the shield-surfing physics.
///
/// Only the fields read by the decompiled code are named; the rest of the layout is still
/// unknown.
struct ShieldSurfingParams {
    /// Maximum speed in km/h that the shield may be launched at.
    f32 mMaxSpeedKmh = 60.0f;  // 0x00
    /// Lower bound for the gravity scale.
    f32 mMinGravityScale = 1.0f;  // 0x04
    u8 _08[0x94 - 0x08];          // 0x08

    /// Speed at which the water buoyancy scaling starts to ramp up, in km/h.
    f32 mBuoyancySpeedMin = 10.0f;  // 0x94
    /// Speed range over which the water buoyancy scaling ramps up, in km/h.
    f32 mBuoyancySpeedRange = 40.0f;  // 0x98
    /// Water buoyancy scale at mBuoyancySpeedMin.
    f32 mBuoyancyScaleMin = 0.1f;  // 0x9c
    /// Water buoyancy scale at mBuoyancySpeedMin + mBuoyancySpeedRange.
    f32 mBuoyancyScaleMax = 0.7f;  // 0xa0
    u8 _a4[0xc8 - 0xa4];           // 0xa4

    /// Local pivot where the shield is attached to the character.
    sead::Vector3f mPivot{0.0f, 0.1f, 0.0f};  // 0xc8
};

ShieldSurfingParams sParams;

f32 getFrameDelta() {
    auto* settings = aal::SystemAccessor::getSettings();
    if (settings != nullptr)
        return settings->getFrameDelta();

    return 1.0f / 30.0f;
}

/// Fades out the SLink event held by @a handle, logging the asset key name.
void fadeSLink(xlink2::HandleSLink& handle, s32 fade) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(fade);
}

}  // namespace

namespace uking::act {

// NON_MATCHING: the stores of the default member values are scheduled differently (adjacent
// stores are paired differently) and the zero/up vectors are loaded through one shared base
// register; only instruction scheduling and register allocation differ.
ShieldSurfingPhysics::ShieldSurfingPhysics(ksys::phys::RigidBody* rigid_body,
                                           ksys::phys::RigidBody* character_rigid_body,
                                           ksys::phys::ContactPointInfo* contact_point_info,
                                           ksys::phys::CollisionInfo* collision_info,
                                           ksys::phys::CharacterController* character_controller)
    : mRigidBody(rigid_body), mCharacterRigidBody(character_rigid_body),
      mContactPointInfo(contact_point_info), mCollisionInfo(collision_info),
      mCharacterController(character_controller) {
    mLayerMaskBuilder.addLayer(ksys::phys::ContactLayer::EntityGround);
    mLayerMaskBuilder.addLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    mLayerMaskBuilder.addLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mLayerMaskBuilder.addLayer(ksys::phys::ContactLayer::EntityObject);
    mLayerMaskBuilder.addLayer(ksys::phys::ContactLayer::EntityTree);

    mRigidBody->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
    mRigidBody->enableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
}

ShieldSurfingPhysics::~ShieldSurfingPhysics() {
    fadeSLink(mBumpSound, -1);
}

// NON_MATCHING: the initialisers of the constraint parameters are emitted in a different order
// and the zero pivot vectors are loaded through a single base register; only instruction
// scheduling and register allocation differ.
ShieldSurfingPhysics* ShieldSurfingPhysics::make(ksys::phys::InstanceSet* instance,
                                                 sead::Heap* heap) {
    auto* rigid_body_set = instance->findBodyGroupByName("Player");

    auto* physics = new (heap, 8) ShieldSurfingPhysics(
        rigid_body_set->findBodyByHavokName("SurfingBody"),
        rigid_body_set->findBodyByHavokName("SurfingCharacter"),
        instance->getContactPointInfo(instance->findContactPointInfo("Surfing")),
        instance->getCollisionInfo(instance->findCollisionInfo("SurfingBody")),
        instance->getCharacterController());

    physics->mRigidBody->setExcludeFromRayCasts();

    ksys::phys::BAndSCs::Param param;
    param.mBodyA = physics->mRigidBody;
    param.mBodyB = physics->mCharacterController->getRigidBody();
    physics->mConstraint = ksys::phys::BAndSCs::make(param, heap);

    return physics;
}

void ShieldSurfingPhysics::free(ShieldSurfingPhysics* physics) {
    ksys::phys::Constraint::destroy(physics->mConstraint);
    physics->mConstraint = nullptr;
    delete physics;
}

// NON_MATCHING: the stores of the reset field values are scheduled differently (adjacent stores
// are paired differently and the inertia vector is materialised with separate stores); only
// instruction scheduling and register allocation differ.
void ShieldSurfingPhysics::start(f32 friction_scale) {
    mFrictionScale = friction_scale;
    mFrictionScale2 = 1.0f;

    sead::Matrix34f transform;
    mCharacterController->getRigidBodyTransform(&transform);

    sead::Vector3f velocity;
    mCharacterController->getVelocity(&velocity);

    transform.m[0][3] += 0.0f;
    transform.m[1][3] += 0.04512f;
    transform.m[2][3] += 0.0f;

    mRigidBody->setTransform(transform);
    mRigidBody->setLinearVelocity(velocity);
    mRigidBody->addToWorld();
    mRigidBody->setGravityFactor(1.0f);
    mRigidBody->setMaxLinearVelocity((sParams.mMaxSpeedKmh * 1000.0f) / 3600.0f);
    mRigidBody->setFrictionScale(mFrictionScale);
    mContactPointInfo->setSkipDisabledContacts(1);
    mRigidBody->setMass(200.0f);

    mCharacterRigidBody->setTransform(transform);
    mCharacterRigidBody->setLinearVelocity(velocity);
    mCharacterRigidBody->addToWorld();
    mCharacterRigidBody->setGravityFactor(1.0f);
    mCharacterRigidBody->setMaxLinearVelocity((sParams.mMaxSpeedKmh * 1000.0f) / 3600.0f);

    mVelocity = velocity;

    mState = -2;
    mAirTime = 0.0f;
    mStartTransform = transform;
    mStartTransform2 = transform;
    mInertiaLocal = sead::Vector3f(1.0f, 1.0f, 0.2f);
    mGroundNormal = sead::Vector3f::ey;
    mSteepGroundNormal = sead::Vector3f::ey;
    mMaxContactHeight = 0.0f;
    mStrongImpact = 0;
    mImpactNormal = sead::Vector3f::ey;
    mFlags = (mFlags & ~0x3ff) | 0x101;
    mHorizontalMoveDir = sead::Vector3f::zero;
    mCounter = 0;

    // Value 2 has no named enumerator in ksys::act::MotionType (which only defines 0, 1, 3).
    mCharacterController->setMotionType(static_cast<ksys::act::MotionType>(2));
    mCharacterController->mFlags2.resetBit(3);

    mConstraint->setPivot(sParams.mPivot, sead::Vector3f::zero);
    mConstraint->attachBody(mCharacterRigidBody);
    mConstraint->enable();
}

// NON_MATCHING: the scratch GroundContactInfo is placed at a different stack offset and the
// velocity clamp and its constant loads are scheduled differently; only instruction scheduling,
// register allocation and stack layout differ.
void ShieldSurfingPhysics::calc(ksys::act::PlayerLink* link, ksys::as::ASList* as_list) {
    if ((mFlags & 0x201) != 1)
        return;

    GroundContactInfo info;
    info.mASList = as_list;

    analyzeGroundContacts(&info, link);
    splitVelocityByGroundNormal(&info);

    sead::Vector3f velocity;
    mRigidBody->getLinearVelocity(&velocity);
    velocity.y = 0.0f;

    const f32 speed = velocity.length();
    f32 speed_factor =
        (speed * 3600.0f / 1000.0f - sParams.mBuoyancySpeedMin) / sParams.mBuoyancySpeedRange;
    speed_factor = sead::Mathf::clamp(speed_factor, 0.0f, 1.0f);
    const f32 buoyancy = sParams.mBuoyancyScaleMin +
                         speed_factor * (sParams.mBuoyancyScaleMax - sParams.mBuoyancyScaleMin);
    mRigidBody->setWaterBuoyancyScale(buoyancy);
    mCharacterRigidBody->setWaterBuoyancyScale(buoyancy);

    mGravityScale = sead::Mathf::max(mGravityScale - 0.02f, sParams.mMinGravityScale);
    mRigidBody->setGravityFactor(mGravityScale);
    mCharacterRigidBody->setGravityFactor(mGravityScale);

    const f32 max_velocity = (mFlags & 2) ? (sParams.mMaxSpeedKmh * 1000.0f) / 3600.0f : 138.88889f;
    mRigidBody->setMaxLinearVelocity(max_velocity);
    mCharacterRigidBody->setMaxLinearVelocity(max_velocity);

    auto* physics_system = ksys::phys::System::instance();
    mGravityVelocity +=
        physics_system->getGravity() * mGravityScale * physics_system->getDeltaTime();

    if (mFlags & 2)
        calcGroundedMaybe(&info);
    else
        calcAirborneMaybe(&info);

    updateFrictionScale(&info);

    sead::Vector3f character_velocity;
    mRigidBody->getLinearVelocity(&character_velocity);
    character_velocity += mCharacterController->mGravity * physics_system->getDeltaTime();
    mRigidBody->setGravityFactor(0.0f);
    mCharacterRigidBody->setGravityFactor(0.0f);

    const sead::Vector3f& dir = mCharacterController->mLinearVelocity;
    const f32 dot = character_velocity.dot(dir);
    const f32 clamped =
        sead::Mathf::clamp(dot, -sead::Mathf::maxNumber(), mCharacterController->mMaxSpeed);
    character_velocity = character_velocity - dir * dot + dir * clamped;
    mRigidBody->setLinearVelocity(character_velocity);

    sead::Vector3f upright_a;
    sead::Vector3f upright_b;
    calcUprightAngularVelocity(&info, &upright_a, &upright_b, as_list);
    info.mShieldAngularVelocity += upright_a;
    info.mCharacterAngularVelocity += upright_b;

    mRigidBody->setAngularVelocity(info.mShieldAngularVelocity);
    mCharacterRigidBody->setAngularVelocity(info.mCharacterAngularVelocity);
    mCharacterRigidBody->setLinearVelocity(character_velocity);

    if (mCharacterController->isRigidBodyAddedToWorld()) {
        mCharacterController->setAngularVelocity(info.mCharacterAngularVelocity);
        mCharacterController->setVelocity(character_velocity);

        if (mFlags & 0x100) {
            if (mCounter == 0) {
                mCounter = 1;
            } else {
                sead::Vector3f position_a;
                mCharacterController->getPosition(&position_a);
                sead::Vector3f position_b;
                mCharacterRigidBody->getPosition(&position_b);

                position_a += sead::Vector3f::ey;
                position_b += sead::Vector3f::ey * 0.5f;

                ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
                query.setLayers(mLayerMaskBuilder);
                query.setStartAndEnd(position_a, position_b);
                if (query.worldRayCast(ksys::phys::ContactLayerType::Entity))
                    mFlags |= 0x200;

                if (!(mFlags & 0x200) && mCounter >= 2) {
                    mCharacterController->setContactAll();
                    mCharacterController->disableContactLayer(
                        ksys::phys::ContactLayer::EntityWater);
                    mFlags &= ~0x200;
                }

                mCounter++;
            }
        }
    }

    updateAS(as_list, &info);
    applyVelocityToCharacterController(&info);
    emitSLinkEvents(&info);

    mRigidBody->getPosition(&mPosition);
    mRigidBody->getLinearVelocity(&mVelocity);

    if (mFlags & 2)
        mAirTimer = 0.0f;

    mSLinkTimer += getFrameDelta();
}

// NON_MATCHING: the velocity projection is computed with the multiplication operands swapped and
// the zero-vector stores of the scratch state are scheduled differently; only instruction
// scheduling and register allocation differ.
void ShieldSurfingPhysics::splitVelocityByGroundNormal(GroundContactInfo* info) {
    mRigidBody->getLinearVelocity(&info->mLinearVelocity);

    if ((mFlags & 2) && mGravityVelocity.y > 0.0f && info->mLinearVelocity.y > 0.0f) {
        info->mLinearVelocity.y =
            sead::Mathf::max(info->mLinearVelocity.y - mGravityVelocity.y, 0.0f);
        mRigidBody->setLinearVelocity(info->mLinearVelocity);
    }

    const sead::Vector3f velocity = info->mLinearVelocity;
    info->mVelocityProjection = info->mBasisX * velocity.dot(info->mBasisX);
    info->mVelocityTangent = velocity - info->mVelocityProjection;
    info->mAngularVelocityAdd = sead::Vector3f::zero;
    info->mSpeed = velocity.length() * 3600.0f / 1000.0f;
    info->mTangentDot = info->mVelocityTangent.dot(info->mBasisZ);
    info->mShieldAngularVelocity = sead::Vector3f::zero;
    info->mCharacterAngularVelocity = sead::Vector3f::zero;
    info->mSpeedScale = 1.0f;
    info->mOnGround = false;
}

// NON_MATCHING: the control flow, helper calls and memory accesses match the original; only
// register allocation and scheduling differ. The original spills more of the intermediate vectors
// to the stack and materialises an extra begin iterator, which makes this build slightly smaller.
void ShieldSurfingPhysics::analyzeGroundContacts(GroundContactInfo* info,
                                                 ksys::act::PlayerLink* link) {
    ksys::phys::RigidBody* body = mRigidBody;

    body->getTransform(&info->mTransform);
    info->mBasisX.set(info->mTransform.m[0][0], info->mTransform.m[1][0], info->mTransform.m[2][0]);
    info->mBasisY.set(info->mTransform.m[0][1], info->mTransform.m[1][1], info->mTransform.m[2][1]);
    info->mBasisZ.set(info->mTransform.m[0][2], info->mTransform.m[1][2], info->mTransform.m[2][2]);
    info->mHasTaggedContact = false;

    bool ray_hit = false;
    bool ray_hit_shallow = false;
    {
        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        query.setLayers(mLayerMaskBuilder);

        sead::Vector3f dir = info->mBasisZ;
        dir.y = 0.0f;
        const f32 dir_len = dir.normalize();
        if (dir_len > sead::Mathf::epsilon()) {
            sead::Vector3f position;
            body->getPosition(&position);
            position.y += 0.6f;
            query.setStartAndDisplacementScaled(position, dir, 2.0f);
            if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
                ray_hit = true;
                ray_hit_shallow = query.getHitNormal().dot(sead::Vector3f::ey) <= 0.25f;
            }
        }
    }

    info->mPlayerLink = link;
    info->mGrounded = (mFlags >> 1) & 1;

    sead::Vector3f forward = -info->mBasisZ;
    forward.y = 0.0f;
    forward.normalize();

    sead::Vector3f com;
    body->getCenterOfMassInWorld(&com);

    mStrongImpact = 0;
    mImpactNormal = sead::Vector3f::ey;

    sead::Vector3f contact_sum(0.0f, 0.0f, 0.0f);
    sead::Vector3f slope_sum(0.0f, 0.0f, 0.0f);
    bool found_steep = false;
    f32 max_vert = 0.0f;
    f32 min_vert = sead::Mathf::maxNumber();

    mCollisionInfo->lock();
    for (auto* colliding = mCollisionInfo->getCollidingBodies().front(); colliding;
         colliding = mCollisionInfo->getCollidingBodies().next(colliding)) {
        ksys::phys::RigidBody* other = colliding->bodies[0];
        if (!other)
            continue;

        ksys::phys::ContactPointInfo* contact_info = other->getContactPointInfo();
        if (!contact_info || contact_info->getNumContactPoints() == 0)
            continue;

        const auto end = contact_info->end();
        for (auto it = contact_info->begin(); it != end; ++it) {
            sead::Vector3f point;
            it.getPointPosition(&point, ksys::phys::ContactPointInfo::Iterator::Point::BodyA);

            const ksys::phys::ContactPoint* contact = it.getPoint();
            const sead::Vector3f normal = contact->separating_normal;
            const sead::Vector3f inv_normal = -normal;

            const f32 vert = point.y - com.y;
            const f32 along = forward.dot(com - point);

            if (vert <= 0.5f) {
                if (!ray_hit_shallow || inv_normal.y > 0.25f) {
                    contact_sum -= normal;

                    ksys::phys::RigidBody* contact_body = contact->body_b;
                    if (contact_body) {
                        auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(
                            contact_body->getUserTag());
                        if (tag) {
                            ksys::act::ActorLinkConstDataAccess accessor;
                            tag->acquireActor(&accessor);
                            if (accessor.hasTag(0x8edb9511))
                                info->mHasTaggedContact = true;
                        }
                    }
                }

                if (along > 0.01f)
                    slope_sum -= normal;
            } else if (along > 0.01f && forward.dot(inv_normal) > 0.7f && inv_normal.y < 0.42f) {
                found_steep = true;
            }

            if (vert > max_vert)
                max_vert = vert;
            if (point.y < min_vert) {
                min_vert = point.y;
                mMaterialMask = contact->material_mask_b;
            }
        }
    }
    mCollisionInfo->unlock();

    mMaxContactHeight = max_vert;

    if (found_steep) {
        const sead::Vector3f basis_y(info->mTransform.m[0][1], info->mTransform.m[1][1],
                                     info->mTransform.m[2][1]);

        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player, nullptr, 0x80,
            ksys::phys::ShapeCast::Mode::ClosestHit, sead::Vector3f::zero, 0.3f,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
        cast.getContactPointInfo()->setLayerMasks(mLayerMaskBuilder);

        sead::Vector3f cast_dir = info->mBasisZ;
        cast_dir.y = 0.0f;
        const f32 cast_dir_len = cast_dir.normalize();

        f32 max_impulse = 0.0f;
        bool any_impact = false;
        if (cast_dir_len > sead::Mathf::epsilon()) {
            for (int i = 0; i != 2; ++i) {
                const f32 scale = i == 0 ? 0.9f : 1.4f;
                const sead::Vector3f start = com + basis_y * scale;
                const sead::Vector3f end = start + cast_dir * 0.75f;

                cast.setStartAndEnd(start, end);
                ksys::phys::ShapeCast& shape_cast = cast;
                if (!shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes))
                    continue;

                auto* cast_info = cast.getContactPointInfo();
                const auto cast_end = cast_info->end();
                for (auto it = cast_info->begin(); it != cast_end; ++it) {
                    sead::Vector3f point;
                    it.getPointPosition(&point,
                                        ksys::phys::ContactPointInfo::Iterator::Point::BodyB);

                    const ksys::phys::ContactPoint* contact = it.getPoint();
                    const sead::Vector3f normal = contact->separating_normal;

                    sead::Vector3f velocity;
                    contact->body_b->getPointVelocity(&velocity, point);

                    const f32 impact = (velocity - mVelocity).dot(normal);
                    if (impact < 0.0f) {
                        const f32 mass = mCharacterController->getMass();
                        const f32 impulse = sead::Mathf::abs(impact * mass);
                        if (impulse > max_impulse) {
                            mImpactNormal = -normal;
                            max_impulse = impulse;
                        }
                        any_impact = true;
                    }
                }
                info->mImpulse = max_impulse;
            }

            if (info->mImpulse > 500.0f && any_impact)
                mStrongImpact = 1;
        }
    }

    bool found_steep_slope = false;
    bool set_grounded = false;
    if (contact_sum != sead::Vector3f::zero) {
        const f32 contact_len = contact_sum.normalize();
        if (contact_len > sead::Mathf::epsilon()) {
            const sead::Vector3f up_cross = contact_sum.cross(sead::Vector3f::ey);
            const f32 ground_angle =
                sead::Mathf::atan2(up_cross.length(), contact_sum.dot(sead::Vector3f::ey));
            mGroundNormal = contact_sum;

            if (slope_sum != sead::Vector3f::zero) {
                const f32 slope_len = slope_sum.normalize();
                if (slope_len > sead::Mathf::epsilon()) {
                    sead::Vector3f basis_x = info->mBasisX;
                    basis_x.y = 0.0f;
                    basis_x.normalize();

                    sead::Vector3f perp = slope_sum - basis_x * slope_sum.dot(basis_x);
                    perp.normalize();

                    const sead::Vector3f perp_cross = perp.cross(forward);
                    const f32 slope_angle =
                        sead::Mathf::atan2(perp_cross.length(), perp.dot(forward));

                    if (sead::Mathf::rad2deg(slope_angle) < 70.0f) {
                        ksys::phys::SphereCast cast(
                            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player,
                            nullptr, 0x80, ksys::phys::ShapeCast::Mode::ClosestHit,
                            sead::Vector3f::zero, 0.5f, sead::SafeString::cEmptyString,
                            ksys::phys::LowPriority::No);
                        cast.getContactPointInfo()->setLayerMasks(mLayerMaskBuilder);

                        sead::Vector3f start = com;
                        start.y += 0.3f;
                        cast.setStartAndDisplacementScaled(start, -forward, 0.2f);

                        ksys::phys::ShapeCast& shape_cast = cast;
                        if (shape_cast.executeQuery(
                                ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
                            auto* cast_info = cast.getContactPointInfo();
                            const auto end = cast_info->end();
                            auto it = cast_info->begin();
                            if (it != end) {
                                f32 max_dot = -1.0f;
                                f32 min_dot = 1.0f;
                                sead::Vector3f max_normal(0.0f, 0.0f, 0.0f);
                                sead::Vector3f min_normal(0.0f, 0.0f, 0.0f);
                                bool has_max = false;
                                bool has_min = false;
                                do {
                                    const ksys::phys::ContactPoint* contact = it.getPoint();
                                    const sead::Vector3f normal = -contact->separating_normal;
                                    const f32 dot = forward.dot(contact->separating_normal);
                                    if (dot >= max_dot) {
                                        has_max = true;
                                        max_normal = normal;
                                        max_dot = dot;
                                    }
                                    if (dot <= min_dot) {
                                        has_min = true;
                                        min_normal = normal;
                                        min_dot = dot;
                                    }
                                    ++it;
                                } while (it != end);

                                if (has_max && has_min) {
                                    const sead::Vector3f normal_cross =
                                        max_normal.cross(min_normal);
                                    const f32 normal_angle = sead::Mathf::atan2(
                                        normal_cross.length(), max_normal.dot(min_normal));
                                    if (sead::Mathf::rad2deg(normal_angle) >= 45.0f) {
                                        slope_sum += mGroundNormal;
                                        mSteepGroundNormal = slope_sum;
                                        mSteepGroundNormal.normalize();
                                        found_steep_slope = true;
                                    }
                                }
                            }
                        }

                        found_steep_slope &= !(ray_hit || found_steep);
                    }
                }
            }

            set_grounded = sead::Mathf::rad2deg(ground_angle) <= 75.0f;
        }
    }

    mFlags = set_grounded ? (mFlags | 2) : (mFlags & ~2);
    mFlags = found_steep ? (mFlags | 4) : (mFlags & ~4);
    mFlags = found_steep_slope ? (mFlags | 0x20) : (mFlags & ~0x20);

    sead::ControllerBase* controller = link->getControllerBaseMaybe();
    const sead::Vector2f left_stick = controller->getLeftStick();
    info->mLeftStick2 = left_stick;
    info->mLeftStick = left_stick;
}

}  // namespace uking::act
