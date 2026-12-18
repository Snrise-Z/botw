#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physLayerMaskBuilder.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
namespace act {
class Actor;
}  // namespace act
namespace as {
class ASList;
}
namespace phys {
class BAndSCs;
class InstanceSet;
}  // namespace phys
namespace xlink {
class ActorEffects;
}  // namespace xlink
}  // namespace ksys

namespace uking::act {

/// Handles the physics of the shield used to surf on the ground.
class ShieldSurfingPhysics {
public:
    virtual ~ShieldSurfingPhysics();

    SEAD_RTTI_BASE(ShieldSurfingPhysics)

    /// Scratch state describing the contacts found around the shield-surfing body.
    struct GroundContactInfo {
        ksys::act::PlayerLink* mPlayerLink = nullptr;  // 0x00
        ksys::as::ASList* mASList = nullptr;           // 0x08
        bool mGrounded = false;                        // 0x10
        /// Left stick input, cached for other stages of the physics update.
        sead::Vector2f mLeftStick = sead::Vector2f::zero;   // 0x14
        sead::Vector2f mLeftStick2 = sead::Vector2f::zero;  // 0x1c
        /// Horizontal speed in km/h.
        f32 mSpeed = 0.0f;  // 0x24
        /// Whether the shield is considered to be resting on the ground.
        bool mOnGround = false;  // 0x28
        /// Linear velocity of the shield body.
        sead::Vector3f mLinearVelocity = sead::Vector3f::zero;  // 0x2c
        /// Component of mLinearVelocity along mBasisX.
        sead::Vector3f mVelocityProjection = sead::Vector3f::zero;  // 0x38
        /// Component of mLinearVelocity perpendicular to mBasisX.
        sead::Vector3f mVelocityTangent = sead::Vector3f::zero;  // 0x44
        /// Dot product of mVelocityTangent and mBasisZ.
        f32 mTangentDot = 0.0f;  // 0x50
        /// Scaling factor applied to the tangential velocity.
        f32 mSpeedScale = 1.0f;  // 0x54
        /// Local basis of the shield body; the defaults form the identity basis.
        sead::Vector3f mBasisX = sead::Vector3f::ex;  // 0x58
        sead::Vector3f mBasisY = sead::Vector3f::ey;  // 0x64
        sead::Vector3f mBasisZ = sead::Vector3f::ez;  // 0x70
        /// Extra linear velocity added to the shield body. Only the vertical component is used:
        /// it holds the jump impulse while the jump button is being pressed.
        sead::Vector3f mVelocityAdd = sead::Vector3f::zero;  // 0x7c
        /// Angular velocity to apply to the shield body.
        sead::Vector3f mShieldAngularVelocity = sead::Vector3f::zero;  // 0x88
        /// Angular velocity to apply to the character's rigid body.
        sead::Vector3f mCharacterAngularVelocity = sead::Vector3f::zero;  // 0x94
        sead::Matrix34f mTransform = sead::Matrix34f::ident;              // 0xa0
        f32 mImpulse = 0.0f;                                              // 0xd0
        sead::Matrix34f mTransform2 = sead::Matrix34f::ident;             // 0xd4
        /// Set when one of the contacts belongs to an actor with the shield-surf tag.
        bool mHasTaggedContact = false;  // 0x104
    };
    KSYS_CHECK_SIZE_NX150(GroundContactInfo, 0x108);

    static ShieldSurfingPhysics* make(ksys::phys::InstanceSet* instance, sead::Heap* heap);
    static void free(ShieldSurfingPhysics* physics);

    /// Enables surfing physics and snaps both rigid bodies to the character controller.
    void start(f32 friction_scale);
    /// Updates the surfing physics for one frame.
    void calc(ksys::act::PlayerLink* link, ksys::as::ASList* as_list);

    /// Inspects the shield body's contacts to determine the ground normal, whether the
    /// shield is resting on a steep slope and how hard the shield is being pressed down.
    void analyzeGroundContacts(GroundContactInfo* info, ksys::act::PlayerLink* link);
    /// Splits the shield body's velocity into components along the ground normal and the
    /// tangent plane and stores the result in @a info.
    void splitVelocityByGroundNormal(GroundContactInfo* info);

    /// Updates the shield physics while airborne.
    void calcAirborneMaybe(GroundContactInfo* info);
    /// Updates the shield physics while in contact with the ground.
    void calcGroundedMaybe(GroundContactInfo* info);
    /// Derives the ground friction scale from the contact state.
    void updateFrictionScale(GroundContactInfo* info);
    /// Computes the angular velocity that keeps the shield upright.
    void calcUprightAngularVelocity(GroundContactInfo* info,
                                    sead::Vector3f* shield_angular_velocity,
                                    sead::Vector3f* character_angular_velocity,
                                    ksys::as::ASList* as_list);
    /// Starts or stops the shield-surfing animations.
    void updateAS(ksys::as::ASList* as_list, GroundContactInfo* info);
    /// Applies the computed velocity to the character controller.
    void applyVelocityToCharacterController(GroundContactInfo* info);
    /// Emits the shield-surfing SLink events.
    void emitSLinkEvents(GroundContactInfo* info);
    /// Disables surfing physics and detaches the shield from the world.
    void stop();
    /// Writes a linear velocity to both rigid bodies.
    void setBodiesLinearVelocity(const sead::Vector3f& velocity);

    /// Updates the XLink SLink properties that describe the shield's angle.
    void setShieldSurfAngleXLinkProperties();

private:
    ShieldSurfingPhysics(ksys::phys::RigidBody* rigid_body,
                         ksys::phys::RigidBody* character_rigid_body,
                         ksys::phys::ContactPointInfo* contact_point_info,
                         ksys::phys::CollisionInfo* collision_info,
                         ksys::phys::CharacterController* character_controller);

    /* 0x08 */ ksys::phys::RigidBody* mRigidBody = nullptr;
    /* 0x10 */ ksys::phys::RigidBody* mCharacterRigidBody = nullptr;
    /* 0x18 */ ksys::phys::ContactPointInfo* mContactPointInfo = nullptr;
    /* 0x20 */ ksys::phys::CollisionInfo* mCollisionInfo = nullptr;
    /* 0x28 */ ksys::phys::CharacterController* mCharacterController = nullptr;
    /// Transform the shield body is snapped to when surfing starts.
    /* 0x30 */ sead::Matrix34f mStartTransform = sead::Matrix34f::ident;
    /// Vertical velocity correction accumulated from gravity.
    /* 0x60 */ sead::Vector3f mGravityVelocity{0.0f, -100.0f, 0.0f};
    /// Scale applied to the gravity that is accumulated into mGravityVelocity.
    /* 0x6c */ f32 mGravityScale = 1.0f;
    /* 0x70 */ s32 mState = -2;
    /* 0x74 */ u32 mFlags = 0;
    /// Horizontal direction the shield is moving in while airborne; reset by start().
    /* 0x78 */ sead::Vector3f mHorizontalMoveDir = sead::Vector3f::ez;
    /* 0x84 */ f32 mAirTime = 0.0f;
    /// Second transform the shield body is snapped to when surfing starts.
    /* 0x88 */ sead::Matrix34f mStartTransform2 = sead::Matrix34f::ident;
    /* 0xb8 */ sead::Vector3f mInertiaLocal{1.0f, 1.0f, 0.2f};
    /* 0xc4 */ f32 mAirTimer = 0.0f;
    /// Time the shield has been in the landing animation.
    /* 0xc8 */ f32 mLandTimer = 0.0f;
    /// Time the shield has been resting in the air while airborne.
    /* 0xcc */ f32 mAirRestTimer = 0.0f;
    /// Constraint connecting the shield to the character.
    /* 0xd0 */ ksys::phys::BAndSCs* mConstraint = nullptr;
    /* 0xd8 */ sead::Vector3f mGroundNormal = sead::Vector3f::ey;
    /* 0xe4 */ sead::Vector3f mSteepGroundNormal = sead::Vector3f::ey;
    /* 0xf0 */ sead::Vector3f mVelocity = sead::Vector3f::zero;
    /* 0xfc */ sead::Vector3f mPosition = sead::Vector3f::zero;
    /* 0x108 */ f32 mMaxContactHeight = 0.0f;
    /// Untouched by any code in the binary: the 4-byte gap aligns mLayerMaskBuilder, which
    /// contains a vtable pointer.
    /* 0x10c */ u32 _10c;
    /* 0x110 */ ksys::phys::LayerMaskBuilder mLayerMaskBuilder;
    /* 0x128 */ u32 mStrongImpact = 0;
    /* 0x12c */ sead::Vector3f mImpactNormal = sead::Vector3f::ey;
    /* 0x138 */ ksys::phys::MaterialMask mMaterialMask;
    /// Friction scale requested by start().
    /* 0x150 */ f32 mFrictionScale = 1.0f;
    /* 0x154 */ f32 mFrictionScale2 = 1.0f;
    /// Number of frames the controller has been stuck against something.
    /* 0x158 */ u32 mCounter = 0;
    /// The player actor that is shield surfing. Its equipped shield actor and the player's own
    /// model provide the transforms the surf angle SLink properties are computed from; the
    /// actor's XLink effects are cached in mActorEffects.
    /* 0x160 */ ksys::act::Actor* mPlayerActor = nullptr;
    /// The actor's XLink effects; the SLink user instance is used to emit the surfing sounds.
    /* 0x168 */ ksys::xlink::ActorEffects* mActorEffects = nullptr;
    /// Sound effect played while bumping into something after a big impact.
    /* 0x170 */ xlink2::HandleSLink mBumpSound;
    /// Sound emitted while the shield is being launched into the air.
    /* 0x180 */ xlink2::HandleSLink mJumpSound;
    /// Time accumulated since the last SLink event.
    /* 0x190 */ f32 mSLinkTimer = 0.0f;
};
KSYS_CHECK_SIZE_NX150(ShieldSurfingPhysics, 0x198);

}  // namespace uking::act
