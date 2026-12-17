#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadBitFlag.h>

#include "Game/Actor/Damage/actPlayerDamageStatus.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::act {

/// The radius of the sphere the player casts to probe for walls and other obstacles.
extern const f32 cPlayerCastRadius;
/// Vertical offset above the foot of a waterfall at which the hang/climb action starts.
extern const f32 cWaterFallClimbOffsetY;
/// Mask applied to a yaw index before it is stored.
extern const u32 cYawIdxMask;
/// Converts a full-range yaw index to degrees (360 degrees / 2^32).
extern const f32 cYawIdxToDegrees;

/// A yaw index. The original returns these through memory rather than in a register, so this is
/// modelled as a small wrapper instead of a plain integer. It converts to the underlying index.
class YawIdx {
public:
    YawIdx() = default;
    YawIdx(u32 value) : mValue(value) {}
    YawIdx(const YawIdx& other) : mValue(other.mValue) {}
    operator u32() const { return mValue; }

    u32 mValue = 0;
};

/// Returns the current camera yaw index.
YawIdx getCameraYawIdx();
/// Returns the yaw index stored at @a diff. (The helper currently reads its argument unchanged.)
s32 getYawIdxDiff(s32* diff);

/// Concrete player actor. Only the members needed by already decompiled code are declared.
class Player : public PlayerBase {
    SEAD_RTTI_OVERRIDE(Player, PlayerBase)
public:
    /// The player's ride information. Creates the constraint that keeps the rider attached to
    /// the mount and drives it every frame.
    class RideInfo : public FootRotationRideInfo {
        SEAD_RTTI_OVERRIDE(RideInfo, FootRotationRideInfo)
    public:
        explicit RideInfo(ksys::act::Actor* owner);
        ~RideInfo() override;

        bool onRide(ksys::act::ActorLinkConstDataAccess* access) override;
        void onUnride() override;
        void stopRotation() override;
        void calc() override;

        using FootRotationRideInfo::init;

        /// Creates the fixed constraint that attaches the rider to the mount's "Riding" body.
        void init(ksys::act::Actor* owner);
        /// Destroys the fixed constraint created by init().
        void destroyFixedCs();

        /// Link used while the rider is attached to the mount through the fixed constraint.
        /* 0x1f0 */ ksys::act::BaseProcLink mRideConstraintLink;
        /// Bind information that keeps the rider's model attached to the mount's bone.
        /* 0x200 */ ksys::act::ModelBindInfo mModelBindInfo;
        /// Key of the mount bone the rider is attached to.
        /* 0x2a0 */ gsys::BoneAccessKeyEx mBoneAccessKey;
        /* 0x2d8 */ ksys::phys::Constraint* mFixedCs = nullptr;
        /// The mount's rigid body named "Riding".
        /* 0x2e0 */ ksys::phys::RigidBody* mRidingBody = nullptr;
        /// Angle applied to the attachment constraint.
        /* 0x2e8 */ f32 mAttachAngle = 0.0f;
        /// Threshold used when updating the attachment constraint.
        /* 0x2ec */ f32 mAttachThreshold = 0.0f;
        /* 0x2f0 */ sead::BitFlag8 mFlags;
    };

    void initResidentActors();

    /// Applies the given per-frame velocity to the player's character controller.
    void applyAnimDrivenVelocityToCharController(const sead::Vector3f& velocity);

    /// Plays the animation sequence @a name, blending in over @a blend.
    /// When @a force is false the sequence is only played if it is not already the current one.
    void switchToAnimSequenceMaybe(const char* name, bool force, f32 blend);

    /// Plays @a name as the lower body animation in slot 0. When @a force is false the animation
    /// is only started if it is not already playing.
    void playSlot0Layer1AS(const char* name, f32 blend, bool force);
    /// Stops the lower body animation in slot 0, blending out over @a blend.
    void stopSlot0Layer1AS(f32 blend);
    /// Stops the upper body animation, blending out, when @a x is set.
    void stopUpperBodyAS(bool x);

    /// Returns the player's current facing yaw index.
    YawIdx getFacingYawIdx() const;

    /// Puts away the equipment the player is currently holding.
    void putAwayCurrentEquipment(bool x, bool y);

    /// @return whether the player's current equipment is a sword type.
    bool isSwordEquipmentType();

    /// Rotates the player towards the yaw index @a yaw_idx, blending in over @a blend.
    /// Returns whether the player is now facing the target yaw.
    bool setYawMtx(const s32* yaw_idx, f32 blend, s32 min_step, s32 max_step);

    /// Applies the ordinary per-frame player movement/state updates.
    void actionCommon();

    /// Sets the player's facing direction from an angle index.
    void setFacingYawIdx(const u32* yaw_idx);

    /// @return whether the player currently has a shield equipped.
    bool isShieldEquippedImpl();
    /// Makes the equipped shield visible on the player's model.
    void drawShield();

    /// The player's ragdoll and board physics container.
    PlayerRagdollPhysics* mRagdoll = nullptr;  // 0x1870

    u8 _1878[0x1b18 - 0x1878];  // 0x1878

    /// The player's orientation basis matrix; its third column is the direction the player faces.
    sead::Matrix34f mBasis;  // 0x1b18

    u8 _1b48[0x1c68 - 0x1b48];  // 0x1b48

    /// The yaw index of the direction the player is currently facing.
    u32 mFacingYawIdx;  // 0x1c68

    u8 _1c6c[0x1c84 - 0x1c6c];  // 0x1c6c

    /// The yaw index of the direction towards the player's current target (e.g. a wall or ladder).
    u32 mTargetYawIdx;  // 0x1c84

    u8 _1c88[0x207f - 0x1c88];  // 0x1c88

    /// Set while the player is swimming up a waterfall.
    bool mWaterFallActive;  // 0x207f

    u8 _2080[0x20bc - 0x2080];  // 0x2080

    /// Speed the player climbs a waterfall at.
    ksys::VFRValue mWaterFallClimbSpeed;  // 0x20bc

    u8 _20c8[0x20f0 - 0x20c8];  // 0x20c8

    /// Distance to the end of the waterfall at which the climb ends.
    f32 mWaterFallEndDistance;  // 0x20f0

    u8 _20f4[0x2160 - 0x20f4];  // 0x20f4

    /// Position of the wall the player last hit.
    sead::Vector3f mWallHitPos;  // 0x2160

    u8 _216c[0x2550 - 0x216c];  // 0x216c

    PlayerDamageStatus mDamageStatus;  // 0x2550

    // 0x2690: the un-modelled ride information and the rest of the player-specific status.
    u8 _2690[0x2c38 - 0x2690];  // 0x2690

    /// Link to the sand seal board the player is standing on while wakeboarding.
    ksys::act::BaseProcLink mWakeBoardLink;  // 0x2c38
};

}  // namespace uking::act
