#include "Game/Actor/Player/actShieldSurfingPhysics.h"

#include <aal/Settings.h>
#include <aal/SystemAccessor.h>
#include <controller/seadControllerBase.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadQuat.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Graphics/gfxSkyOcclusion.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Physics/Constraint/physBAndSCs.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physMaterialTable.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace {

/// Tuning values used by the shield-surfing physics.
///
/// The defaults mirror the parameter block in the original binary
/// (.data:0x71024ef680). Only the fields read by the decompiled code are named; the rest of the
/// layout is still unknown.
struct ShieldSurfingParams {
    /// Maximum speed in km/h that the shield may be launched at.
    f32 mMaxSpeedKmh = 60.0f;  // 0x00
    /// Lower bound for the gravity scale.
    f32 mMinGravityScale = 1.0f;  // 0x04
    u8 _08[0x24 - 0x08];          // 0x08

    /// Scale the tangential velocity is reduced to when the stick is pushed fully backwards.
    f32 mReverseBrakeScale = 0.96f;  // 0x24
    /// Speed in km/h at which the tangential velocity scale reaches mHighSpeedScale.
    f32 mHighSpeed = 60.0f;  // 0x28
    /// Tangential velocity scale for speeds at or above mHighSpeed.
    f32 mHighSpeedScale = 0.9f;  // 0x2c
    /// Speed in km/h at which the tangential velocity scale reaches mLowSpeedScale.
    f32 mLowSpeed = 30.0f;  // 0x30
    /// Tangential velocity scale for speeds at or below mLowSpeed.
    f32 mLowSpeedScale = 0.85f;  // 0x34
    /// How much the tangential velocity is shortened (scaled by the speed scale) when one of
    /// the contacts belongs to an actor with the shield-surf physics user tag.
    f32 mTaggedContactSpeedLoss = 0.03f;  // 0x38
    /// Angle in degrees around which the tangential velocity is rolled about the shield's X axis.
    f32 mRollAngleDegrees = 3.0f;  // 0x3c
    /// Additional tangential velocity length applied at high speeds.
    f32 mExtraLengthScaleHigh = 0.6f;  // 0x40
    /// Additional tangential velocity length applied at low speeds.
    f32 mExtraLengthScaleLow = 0.3f;  // 0x44
    /// Drag applied to the tangential velocity while the stick is not pushed forwards.
    f32 mTangentDrag = 0.02f;  // 0x48
    /// Steering angular velocity applied at high speeds.
    f32 mSteerScaleHigh = 3.0f;  // 0x4c
    /// Steering angular velocity applied at low speeds.
    f32 mSteerScaleLow = 1.0f;  // 0x50
    /// Forward speed below which the steering is weakened proportionally to the speed squared.
    f32 mSteerSpeedThreshold = 50.0f;  // 0x54
    /// Scale applied to the steering while the pad's R button is held.
    f32 mSteerHeldScale = 3.0f;  // 0x58
    /// Scale applied to the angular velocity the rigid bodies already have.
    f32 mAngularVelocityScale = 0.5f;  // 0x5c
    /// Vertical velocity applied when the jump button is triggered.
    f32 mJumpVelocity = 11.0f;  // 0x60
    /// Scale applied to the velocity difference while the shield is on a steep slope.
    f32 mSteepSlopePushScale = 0.5f;  // 0x64
    /// Angle in degrees by which the shield's direction may change before it counts as flipped.
    f32 mMaxDirectionChangeAngle = 90.0f;  // 0x68
    /// Rate at which the air time decreases per unit of left stick input.
    f32 mAirTimeDecayRate = 0.05f;  // 0x6c
    /// Time after which the shield is considered to have landed.
    f32 mLandTimerThreshold = 5.0f;  // 0x70
    /// Friction product below which the shield slides smoothly instead of grinding.
    f32 mFrictionThreshold = 0.4f;  // 0x74
    /// Tilt from the world up at which the shield counts as not upright, in degrees.
    f32 mNotUprightAngleDegrees = 75.0f;  // 0x78
    /// Blend factor of the uprighting rotation while the shield is on the ground.
    f32 mUprightBlendGrounded = 0.5f;  // 0x7c
    /// Air time after which the remembered ground normal is reset to the world up.
    f32 mGroundNormalResetTime = 5.0f;  // 0x80
    /// Blend factor of the uprighting rotation while the shield is airborne.
    f32 mUprightBlendAirborne = 0.1f;  // 0x84
    /// Vertical speed below which the shield is considered to be resting in the air.
    f32 mAirRestMaxVerticalSpeed = 0.2f;  // 0x88
    /// Height difference from the shield's current position below which it is considered to be
    /// resting in the air.
    f32 mAirRestMaxHeightDelta = 0.05f;  // 0x8c
    /// Time the shield has to rest in the air before mFlags gains the air rest flag.
    f32 mAirRestTime = 20.0f;  // 0x90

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

/// Names of the animations selected by updateAS, indexed by the AS state.
const char* sSurfASNames[] = {"SurfingSlide", "SurfingLand", "SurfingAir", "SurfingJump",
                              "SurfingNG"};

/// Friction values of the surfaces the shield can slide on. The shield's friction scale is
/// normalised to the lowest one so it slides the same way on every surface (.rodata:0x7101ec1c90).
constexpr f32 sMaterialFrictions[] = {0.02f, 0.12f, 0.4f};
/// Tolerance used to detect which of the sMaterialFrictions values a pair friction is equal to.
constexpr f32 cFrictionEpsilon = 0.001f;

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

/// Whether the event behind @a handle is still the one the handle refers to.
bool isSLinkPlaying(xlink2::HandleSLink& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == u32(handle.getCreateId());
}

/// Computes the angular velocity @a body would need to rotate part of the way towards the
/// rotation that makes its Y axis point along @a normal.
KSYS_ALWAYS_INLINE void computeUprightAngularVelocity(ksys::phys::RigidBody* body,
                                                      const sead::Vector3f& normal, f32 blend,
                                                      sead::Vector3f* out) {
    sead::Matrix34f transform;
    body->getTransform(&transform);

    sead::Quatf rotation;
    rotation.makeVectorRotation(transform.getBase(1), normal);

    sead::Matrix34f rotation_matrix;
    rotation_matrix.fromQuat(rotation);

    sead::Matrix34f target;
    target.setMul(rotation_matrix, transform);

    sead::Matrix34f result;
    result.slerpTo(transform, target, blend);

    body->computeAngularVelocity(out, result);
}

}  // namespace

namespace uking::act {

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

// NON_MATCHING: the reset stores are paired differently (the inertia vector, the air timer and
// the two following zeroed floats are written as two stores instead of three) and the constant
// vectors are loaded in a different order; only instruction scheduling and register allocation
// differ.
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
    mLandTimer = 0.0f;
    mAirRestTimer = 0.0f;
    mInertiaLocal = sead::Vector3f(1.0f, 1.0f, 0.2f);
    mAirTimer = 0.0f;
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

// NON_MATCHING: the scratch GroundContactInfo is placed at a different stack offset (0x148
// instead of 0x138) and the velocity clamp products are scheduled differently. The sound
// frame-delta helper at 0x710105e3a4 (SystemAccessor::getSettings(), falling back to 1/30 s) is
// inlined instead of being called. The values stored are identical.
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

    sead::Vector3f shield_angular_velocity;
    sead::Vector3f character_angular_velocity;
    calcUprightAngularVelocity(&info, &shield_angular_velocity, &character_angular_velocity,
                               as_list);
    info.mShieldAngularVelocity += shield_angular_velocity;
    info.mCharacterAngularVelocity += character_angular_velocity;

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
    info->mVelocityAdd = sead::Vector3f::zero;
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

// NON_MATCHING: the control flow, memory accesses and constants match the original; only
// instruction scheduling and register allocation differ. The original rematerialises the speed
// blend before its second use instead of keeping it in a float register, so some vector
// components are held in integer registers.
void ShieldSurfingPhysics::calcGroundedMaybe(GroundContactInfo* info) {
    if (info->mLeftStick.y < 0.0f) {
        const f32 brake = sead::Mathf::clamp(info->mLeftStick.y + 1.0f, 0.0f, 1.0f);
        info->mVelocityTangent *= sead::lerp(sParams.mReverseBrakeScale, 1.0f, brake);
    }

    f32 speed_scale;
    if (info->mSpeed >= sParams.mHighSpeed)
        speed_scale = sParams.mHighSpeedScale;
    else if (info->mSpeed <= sParams.mLowSpeed)
        speed_scale = sParams.mLowSpeedScale;
    else
        speed_scale =
            sParams.mLowSpeedScale + (info->mSpeed - sParams.mLowSpeed) *
                                         (sParams.mHighSpeedScale - sParams.mLowSpeedScale) /
                                         (sParams.mHighSpeed - sParams.mLowSpeed);
    info->mSpeedScale = speed_scale;

    // The part of the tangential velocity that points along the shield's Z axis, and its direction.
    const sead::Vector3f projection = info->mBasisZ * info->mVelocityTangent.dot(info->mBasisZ);
    sead::Vector3f direction = projection;
    f32 direction_length = direction.normalize();
    if (info->mHasTaggedContact)
        direction_length *= 1.0f - info->mSpeedScale * sParams.mTaggedContactSpeedLoss;

    sead::Quatf roll;
    roll.setAxisAngle(info->mBasisX, sParams.mRollAngleDegrees);
    direction.rotate(roll);

    const f32 forward_speed = info->mVelocityProjection.length();

    sead::Vector3f tangent = info->mVelocityTangent - projection;

    const f32 speed_blend = sead::Mathf::clamp(
        (info->mSpeed - sParams.mLowSpeed) / (sParams.mHighSpeed - sParams.mLowSpeed), 0.0f, 1.0f);
    const f32 extra_scale =
        sParams.mExtraLengthScaleHigh -
        (sParams.mExtraLengthScaleHigh - sParams.mExtraLengthScaleLow) * speed_blend;
    const f32 extra_length =
        direction_length + (1.0f - info->mSpeedScale) * forward_speed * extra_scale;
    tangent += direction * extra_length;
    tangent -=
        tangent * (sParams.mTangentDrag * (1.0f - sead::Mathf::clampMin(info->mLeftStick.y, 0.0f)));
    info->mVelocityTangent = tangent;
    if (info->mTangentDot < 0.0f)
        info->mVelocityTangent.set(0.0f, 0.0f, 0.0f);

    // Steering: tilting the stick left or right rolls both rigid bodies around their Y axis.
    f32 steer_input =
        sParams.mSteerScaleHigh - (sParams.mSteerScaleHigh - sParams.mSteerScaleLow) * speed_blend;
    if (forward_speed < sParams.mSteerSpeedThreshold) {
        const f32 ratio = forward_speed / sParams.mSteerSpeedThreshold;
        steer_input *= ratio * ratio;
    }
    f32 steer = -(steer_input * info->mLeftStick.x);
    if (info->mPlayerLink->getControllerBaseMaybe()->isHold(0x4000))
        steer *= sParams.mSteerHeldScale;

    sead::Vector3f angular_velocity;
    mRigidBody->getAngularVelocity(&angular_velocity);
    info->mShieldAngularVelocity.x += angular_velocity.x * sParams.mAngularVelocityScale;
    info->mShieldAngularVelocity.y += steer;
    info->mShieldAngularVelocity.z += angular_velocity.z * sParams.mAngularVelocityScale;

    mCharacterRigidBody->getAngularVelocity(&angular_velocity);
    info->mCharacterAngularVelocity.x += angular_velocity.x * sParams.mAngularVelocityScale;
    info->mCharacterAngularVelocity.y += steer;
    info->mCharacterAngularVelocity.z += angular_velocity.z * sParams.mAngularVelocityScale;

    if (info->mPlayerLink->isJumpButtonTrig()) {
        mGravityVelocity.y = sParams.mJumpVelocity;
        info->mVelocityAdd.y = sParams.mJumpVelocity;
        info->mOnGround = true;
    }

    info->mASList->setObjectValue(10, 0, info->mVelocityTangent.length() / 30.0f);

    sead::Vector3f velocity =
        info->mVelocityProjection * info->mSpeedScale + info->mVelocityTangent;
    velocity += info->mVelocityAdd;
    mRigidBody->setLinearVelocity(velocity);

    // On a steep slope, push the shield back towards the velocity it had in the previous frame.
    if ((mFlags & 0x20) && mGravityVelocity.y <= 0.0f) {
        sead::Vector3f current_velocity;
        mRigidBody->getLinearVelocity(&current_velocity);
        const f32 velocity_diff = (mVelocity - current_velocity).length();

        sead::Vector3f push_direction =
            info->mBasisZ - mSteepGroundNormal * info->mBasisZ.dot(mSteepGroundNormal);
        push_direction.normalize();

        current_velocity += push_direction * velocity_diff * sParams.mSteepSlopePushScale;
        mRigidBody->setLinearVelocity(current_velocity);
    }

    mRigidBody->getTransform(&info->mTransform2);
    mAirTime = 0.0f;

    if (!info->mGrounded) {
        mStartTransform2 = mStartTransform;
        mInertiaLocal.set(0.0f, 0.0f, 0.2f);

        sead::Vector3f direction_z(info->mBasisZ.x, 0.0f, info->mBasisZ.z);
        direction_z.normalize();
        sead::Vector3f start_direction(mStartTransform.m[0][2], 0.0f, mStartTransform.m[2][2]);
        start_direction.normalize();

        const f32 angle = sead::Mathf::atan2(direction_z.cross(start_direction).length(),
                                             direction_z.dot(start_direction));
        if (sead::Mathf::rad2deg(angle) > sParams.mMaxDirectionChangeAngle)
            mFlags |= 8;
    }
}

// NON_MATCHING: only codegen differences: the loads of the velocity and of the transform are
// scheduled differently and one extra callee-saved register is used for the parameter block.
void ShieldSurfingPhysics::calcAirborneMaybe(GroundContactInfo* info) {
    info->mLeftStick2.set(0.0f, 0.0f);
    info->mASList->setObjectValue(10, 0, 1.0f);

    mRigidBody->getTransform(&info->mTransform2);

    if ((mHorizontalMoveDir.x == 0.0f && mHorizontalMoveDir.y == 0.0f &&
         mHorizontalMoveDir.z == 0.0f) ||
        info->mGrounded) {
        const sead::Vector3f velocity(info->mLinearVelocity.x, 0.0f, info->mLinearVelocity.z);
        const f32 length = velocity.length();
        mAirTime = 0.0f;
        if (length > 0.0f)
            mHorizontalMoveDir = velocity * (1.0f / length);
    } else {
        mAirTime -= info->mLeftStick.x * sParams.mAirTimeDecayRate;
    }

    if (mAirTimer <= 0.0f) {
        mAirRestTimer = 0.0f;
    } else if (sead::Mathf::abs(info->mLinearVelocity.y) <= sParams.mAirRestMaxVerticalSpeed &&
               sead::Mathf::abs(info->mTransform.m[1][3] - mPosition.y) <=
                   sParams.mAirRestMaxHeightDelta) {
        ksys::Timer::update(&mAirRestTimer, 1.0f);
        if (mAirRestTimer >= sParams.mAirRestTime)
            mFlags |= 0x80;  // the shield is resting in the air
    } else {
        mAirRestTimer = 0.0f;
    }

    ksys::Timer::update(&mAirTimer, 1.0f);
}

// NON_MATCHING: identical semantics; only instruction scheduling and register allocation differ
// in the material lookup (the shield's mask address and material value are computed before the
// flag test instead of after it, and the two table indices end up in the other registers). The
// friction and the resulting scale are the same.
void ShieldSurfingPhysics::updateFrictionScale(GroundContactInfo* info) {
    mFrictionScale2 = 1.0f;

    if (mFlags & 2) {
        // When it is raining, the shield can hit a surface that is above the shield's position
        // (e.g. a puddle), which changes the friction that has to be compensated for.
        if (ksys::world::Manager::instance()->getWeatherMgr()->isRaining()) {
            const sead::Vector3f position(info->mTransform2.m[0][3], info->mTransform2.m[1][3],
                                          info->mTransform2.m[2][3]);

            f32 height = -1.0f;
            ksys::gfx::System::instance()->getSkyOcclusion()->getHeight(
                &height, sead::Vector2f(position.x, position.z));

            if (height < position.y + 0.5f) {
                const ksys::phys::MaterialMask* mask = mFlags & 2 ? &mMaterialMask : nullptr;
                const ksys::phys::Material material = mask->getMaterial();
                const auto* material_table = ksys::phys::System::instance()->getMaterialTable();
                const f32 friction =
                    material_table->getPairProperties(ksys::phys::Material::Surfing, material)
                        .friction;

                // Normalise the friction so the shield slides the same way on every surface: the
                // lowest value needs no compensation, the other two are scaled down to it.
                s32 index = 0;
                if (sead::Mathf::abs(friction - sMaterialFrictions[0]) < cFrictionEpsilon) {
                    // Already the lowest friction.
                } else if (sead::Mathf::abs(friction - sMaterialFrictions[1]) < cFrictionEpsilon) {
                    index = 1;
                } else if (sead::Mathf::abs(friction - sMaterialFrictions[2]) < cFrictionEpsilon) {
                    index = 2;
                }

                if (index != 0)
                    mFrictionScale2 = sMaterialFrictions[sead::Mathi::clampMin(index - 1, 0)] /
                                      sMaterialFrictions[index];
            }
        }
    }

    mRigidBody->setFrictionScale(mFrictionScale * mFrictionScale2);
}

// NON_MATCHING: the control flow, memory accesses and constants match the original; only the
// vectorised form of the quaternion and matrix math, the register allocation and the instruction
// scheduling differ. The original rematerialises the blend weight in each branch and updates the
// flags in two separate read-modify-write paths, while this build merges them into a
// conditionally selected bit.
void ShieldSurfingPhysics::calcUprightAngularVelocity(GroundContactInfo* info,
                                                      sead::Vector3f* shield_angular_velocity,
                                                      sead::Vector3f* character_angular_velocity,
                                                      ksys::as::ASList* as_list) {
    *shield_angular_velocity = sead::Vector3f(0.0f, 0.0f, 0.0f);

    const sead::Vector3f up = sead::Vector3f::ey;
    const sead::Vector3f basis_y = info->mTransform2.getBase(1);
    const f32 tilt = sead::Mathf::atan2(basis_y.cross(up).length(), basis_y.dot(up));

    if (tilt >= sead::Mathf::deg2rad(sParams.mNotUprightAngleDegrees)) {
        bool flip_finished = false;
        if (mFlags & 0x10)
            flip_finished =
                as_list->getCurrentASName(0, 0) == "SurfingNG" && as_list->isASFinished(0, 0);
        if (flip_finished)
            mFlags |= 8;  // the upside-down animation has finished
        else
            mFlags |= 0x10;
    } else {
        mFlags &= ~0x10;
    }

    sead::Vector3f normal = (mFlags & 0x40) ? sead::Vector3f::ey : mGroundNormal;
    f32 blend;
    if (!(mFlags & 2)) {
        if (mAirTimer > sParams.mGroundNormalResetTime) {
            mGroundNormal = sead::Vector3f::ey;
            normal = mGroundNormal;
        }
        blend = sParams.mUprightBlendAirborne;
    } else {
        blend = sParams.mUprightBlendGrounded;

        // Pull the ground normal towards the horizontal direction the shield is facing.
        sead::Vector3f direction = sead::Vector3f(info->mBasisZ.x, 0.0f, info->mBasisZ.z);
        direction.normalize();
        sead::Vector3f normal_horizontal = sead::Vector3f(normal.x, 0.0f, normal.z);
        if (normal_horizontal.normalize() > sead::Mathf::epsilon()) {
            f32 angle = sead::Mathf::atan2(direction.cross(normal_horizontal).length(),
                                           direction.dot(normal_horizontal));
            angle = sead::Mathf::rad2deg(angle);
            f32 weight;
            if (angle <= 90.0f)
                weight = angle / -90.0f + 1.0f;
            else
                weight = (angle + -90.0f) / 90.0f;
            weight = sead::Mathf::clamp(weight, 0.0f, 1.0f);
            normal.x = sead::lerp(sead::Vector3f::ey.x, normal.x, weight);
            normal.y = sead::lerp(sead::Vector3f::ey.y, normal.y, weight);
            normal.z = sead::lerp(sead::Vector3f::ey.z, normal.z, weight);
        }
    }

    computeUprightAngularVelocity(mRigidBody, normal, blend, shield_angular_velocity);
    computeUprightAngularVelocity(mCharacterRigidBody, normal, blend, character_angular_velocity);
}

// NON_MATCHING: the control flow, helper calls and values match the original; only codegen
// differences remain: the length clamp is emitted as a different fused min instruction, the
// scratch state is laid out differently on the stack, and the register allocation and
// instruction scheduling differ. The original calls the sound frame-delta helper while this
// build inlines it.
void ShieldSurfingPhysics::updateAS(ksys::as::ASList* as_list, GroundContactInfo* info) {
    if (as_list->invokeSequenceCallback(0x16, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                        true))
        return;

    as_list->setObjectValue(9, 0, 1.0f);
    as_list->setObjectValue(
        6, 0, sead::Mathf::rad2deg(sead::Mathf::atan2(-info->mLeftStick.x, info->mLeftStick.y)));
    as_list->setObjectValue(1, 0, info->mLeftStick2.x);
    as_list->setObjectValue(2, 0, info->mLeftStick2.y);
    as_list->setObjectValueClamped(0, sead::Mathf::min(info->mLeftStick2.length(), 1.0f), true, 0);

    // The shield is considered to have landed either once it has been falling for long enough or
    // shortly after a landing.
    bool landed = false;
    if ((mFlags & 2) && !info->mGrounded) {
        if (mAirTimer >= sParams.mLandTimerThreshold || mLandTimer < sParams.mLandTimerThreshold)
            landed = true;
    }

    s32 state;
    if (info->mOnGround) {
        state = 3;
    } else {
        const bool need_new_state = mState != 3 || landed || as_list->isASFinished(0, 0);
        if (!need_new_state)
            state = 3;
        else if (info->mGrounded && !(mFlags & 2))
            state = 2;
        else if (mState == 3 && as_list->isASFinished(0, 0))
            state = 2;
        else if (!(mFlags & 2))
            state = mState == -2 ? 2 : -1;
        else if (landed) {
            mLandTimer = 0.0f;
            state = 1;
        } else {
            const ksys::phys::Material material = mMaterialMask.getMaterial();
            const f32 friction = ksys::phys::System::instance()
                                     ->getMaterialTable()
                                     ->getPairProperties(ksys::phys::Material::Surfing, material)
                                     .friction *
                                 mFrictionScale2;
            const s32 old_state = mState;
            ksys::Timer::update(&mLandTimer, 1.0f);
            if (old_state == 1 && !as_list->isASFinished(0, 0))
                state = -1;
            else
                state = friction < sParams.mFrictionThreshold ? 0 : 4;
        }
    }

    if (mFlags & 0x10)
        state = 4;

    if (state != mState && u32(state) < 5) {
        const char* name = sSurfASNames[state];
        as_list->startAnimationMaybe(-1.0f, -1.0f, name, 0, 0, true);
        as_list->startAnimationMaybe(-1.0f, -1.0f, name, 1, 0, true);
        mState = state;
    }
}

// NON_MATCHING: only codegen differences: the direction uses updateVelocity's inlined body and
// the call to the character controller helper is scheduled differently.
void ShieldSurfingPhysics::applyVelocityToCharacterController(GroundContactInfo* info) {
    sead::Vector3f direction(info->mTransform.m[0][2], 0.0f, info->mTransform.m[2][2]);
    if (direction.normalize() > 0.0f)
        mCharacterController->updateVelocity(direction);

    const sead::Vector3f position(info->mTransform.m[0][3], info->mTransform.m[1][3],
                                  info->mTransform.m[2][3]);
    sead::Vector3f velocity;
    mCharacterController->computeLinearVelocity(&velocity, position);
    velocity += mRigidBody->getLinearVelocity();
    mCharacterController->setVelocity(velocity);
}

// NON_MATCHING: the control flow, helper calls and values match the original; only codegen
// differences remain: the sound frame-delta helper is inlined here instead of being called, the
// temporary handle is placed at a different stack offset, and the register allocation and
// instruction scheduling differ.
void ShieldSurfingPhysics::emitSLinkEvents(GroundContactInfo* info) {
    setShieldSurfAngleXLinkProperties();

    mSLinkTimer += getFrameDelta();

    xlink2::UserInstanceSLink* user = mActorEffects ? mActorEffects->mSLinkUserInstance : nullptr;
    xlink2::HandleSLink handle;

    if (!(mFlags & 2)) {
        if (!info->mGrounded)
            return;

        if (isSLinkPlaying(mJumpSound))
            return;

        if (mSLinkTimer >= 0.25f && user != nullptr) {
            user->searchAndEmit("SurfBump", &handle);
            if (isSLinkPlaying(handle))
                mSLinkTimer = 0.0f;
        }

        fadeSLink(mBumpSound, -1);
        return;
    }

    if (!info->mGrounded && mSLinkTimer >= 0.25f && user != nullptr) {
        user->searchAndEmit("SurfLand", &handle);
        if (isSLinkPlaying(handle))
            mSLinkTimer = 0.0f;
    }

    if (info->mPlayerLink->isCutShieldRide()) {
        fadeSLink(mBumpSound, -1);
    } else if (user != nullptr && !isSLinkPlaying(mBumpSound)) {
        user->searchAndEmit("SurfFast", &mBumpSound);
    }

    if (!info->mOnGround)
        return;

    fadeSLink(mJumpSound, -1);
    if (user != nullptr)
        user->searchAndEmit("SurfJump", &mJumpSound);
    fadeSLink(mBumpSound, -1);
}

// NON_MATCHING: only codegen differences: register allocation and instruction scheduling in the
// transform construction and the steep-ground check.
void ShieldSurfingPhysics::stop() {
    if (!(mFlags & 1))
        return;

    mCharacterController->setContactNone();
    mCharacterController->setMotionType(ksys::act::MotionType::InAir);
    mCharacterController->mFlags2.setBit(3);

    sead::Vector3f velocity;
    mRigidBody->getLinearVelocity(&velocity);
    mCharacterController->setVelocity(velocity);
    mConstraint->disable();
    mRigidBody->removeFromWorld();
    mCharacterRigidBody->removeFromWorld();

    sead::Matrix34f transform;
    mCharacterRigidBody->getTransform(&transform);

    sead::Vector3f direction(transform.m[0][2], 0.0f, transform.m[2][2]);
    if (direction.normalize() < 0.0001f)
        direction = sead::Vector3f::ez;

    sead::Vector3f basis_x = sead::Vector3f::ey.cross(direction);
    basis_x.normalize();

    sead::Matrix34f mtx;
    mtx.setBase(0, basis_x);
    mtx.setBase(1, sead::Vector3f::ey);
    mtx.setBase(2, direction);
    mtx.setTranslation(mCharacterRigidBody->getPosition());

    // On a steep slope, clear the controller's speed so it does not keep sliding when surfing
    // is stopped.
    if (mFlags & 2) {
        const sead::Vector3f normal = mGroundNormal;
        if (direction.dot(normal) < 0.0f) {
            const f32 angle = sead::Mathf::atan2(normal.cross(sead::Vector3f::ey).length(),
                                                 normal.dot(sead::Vector3f::ey));
            if (sead::Mathf::rad2deg(angle) >= 45.0f)
                mCharacterController->setSpeed(0.0f);
        }
    }

    mCharacterController->setMtxForWarp(mtx);
    fadeSLink(mBumpSound, -1);
    mFlags &= ~1u;
    mCounter = 0;
}

void ShieldSurfingPhysics::setBodiesLinearVelocity(const sead::Vector3f& velocity) {
    mRigidBody->setLinearVelocity(velocity);
    mCharacterRigidBody->setLinearVelocity(velocity);
}

}  // namespace uking::act
