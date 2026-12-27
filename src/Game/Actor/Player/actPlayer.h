#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadBitFlag.h>

#include "Game/Actor/Damage/actPlayerDamageStatus.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actYawIdx.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::act {

/// The radius of the sphere the player casts to probe for walls and other obstacles.
extern const f32 cPlayerCastRadius;
/// Vertical offset above the foot of a waterfall at which the hang/climb action starts.
extern const f32 cWaterFallClimbOffsetY;
/// Mask applied to a yaw index before it is stored.
extern const u32 cYawIdxMask;

/// Returns the current camera yaw index.
s32 getCameraYawIdx();

/// @return whether the player is reloading, charging or shooting a bow.
bool playerIsReloadingOrChargingOrShootingBow(ksys::act::Actor* player);

class Weapon;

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

        /// Updates the ride state of the reins/mane/saddle actors from the player's AS state.
        void updateRideState();
        /// Disables the fixed constraint and removes the mount's riding body from the world.
        void detachRidingConstraint();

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

    s32 getExtraLife() override;

    void initResidentActors();

    /// Applies the given per-frame velocity to the player's character controller.
    void applyAnimDrivenVelocityToCharController(const sead::Vector3f& velocity);

    /// Plays the animation sequence @a name, blending in over @a blend.
    /// When @a force is false the sequence is only played if it is not already the current one.
    void switchToAnimSequenceMaybe(const char* name, bool force, f32 blend);

    /// Plays the face animation named @a name.
    void playFaceAS(const char* name);

    /// Sets the player's movement velocity from the root motion of the current animation.
    void applyAnimDrivenVelocityToMove();

    /// Updates the tilt of the player's model while swimming on the surface.
    void updateSwimSurfaceTilt();

    /// Moves the player back to the position and orientation stored by setRestartBuf().
    void respawnAtRestartPos();

    /// Plays @a name as the lower body animation in slot 0. When @a force is false the animation
    /// is only started if it is not already playing.
    void playSlot0Layer1AS(const char* name, f32 blend, bool force);
    /// Stops the lower body animation in slot 0, blending out over @a blend.
    void stopSlot0Layer1AS(f32 blend);
    /// Plays @a name as the upper body animation, blending in over @a blend. When @a force is
    /// false the animation is only started if it is not already playing.
    void playUpperBodyAS(const char* name, f32 blend, bool force);
    /// Stops the upper body animation, blending out, when @a x is set.
    void stopUpperBodyAS(bool x);

    /// @return whether the "GrabPouchUpper" animation is currently playing in the upper body slot.
    bool isGrabPouchUpperASActiveImpl();

    /// Rotates the player's orientation basis so that its up axis points towards @a dir, limited
    /// by @a rate (scaled by the frame delta).
    void rotateUpToDirection(const sead::Vector3f& dir, f32 rate);

    /// Puts away the equipment the player is currently holding.
    void putAwayCurrentEquipment(bool x, bool y);

    /// @return whether the player's current equipment is a sword type.
    bool isSwordEquipmentType();

    /// Rotates the player towards the yaw index @a yaw_idx, blending in over @a blend.
    /// Returns whether the player is now facing the target yaw.
    bool setYawMtx(const s32* yaw_idx, f32 blend, s32 min_step, s32 max_step);

    /// Applies the ordinary per-frame player movement/state updates.
    void actionCommon();

    /// Returns whether the player is shield surfing on the ground.
    bool isSurfingOnGround();
    /// Casts a ray from @a start to @a end (the hit position and hit normal are written to the
    /// output pointers when they are not null). Returns whether the ray hit.
    bool rayCastSimple(const sead::Vector3f& start, const sead::Vector3f& end,
                       sead::Vector3f* hit_position, sead::Vector3f* hit_normal);
    /// Returns whether a weapon or item equip animation is playing.
    bool isPlayingWeaponOrItemEquipAS();
    /// Dispatches the unequip logic for the new equipment type.
    void dispatchUnequipByNewEquipType();

    /// Starts unequipping the equipment the player is holding; used by actions that put the
    /// player in a pose that conflicts with the held equipment.
    /// The body (0x710088b2ec) has not been decompiled yet; only its signature is known.
    void startUnequipFromNoneOrShield();

    /// Clears the movement-related player state flags that the player actions set on enter.
    /// The body (0x7100881104) has not been decompiled yet; only its signature is known.
    void clearMoveStateFlagsMaybe();

    /// Removes the player's "Head" body from the physics world.
    /// The body (0x71008732c8) has not been decompiled yet; only its signature is known.
    void removeHeadBodyFromWorld();
    /// Adds the player's "Head" body back to the physics world.
    /// The body (0x7100873264) has not been decompiled yet; only its signature is known.
    void addHeadBodyToWorld();

    /// Sets the player's equipment type name from the equipment type @a type and applies it.
    /// The body (0x710088d564) has not been decompiled yet; only its signature is known.
    void setNewEquipmentTypeName(s32 type);

    /// Plays the "ItemCommonStart" upper body animation.
    /// The body (0x710088c320) has not been decompiled yet; only its signature is known.
    void itemCommonStartMaybe();

    /// @return whether the player still has life left or is in a state that keeps it alive.
    /// The body (0x7100884510) has not been decompiled yet; only its signature is known.
    bool stillAliveImpl();

    /// Updates the facing yaw and the damage-direction animation key from the direction the
    /// player was damaged from.
    /// The body (0x7100884fcc) has not been decompiled yet; only its signature is known.
    void updateDamageDirectionASKey();

    /// Sets the player's facing direction from an angle index.
    void setFacingYawIdx(const u32* yaw_idx);

    /// @return the angle index of the direction the player is currently facing.
    YawIdx getFacingYawIdx() const;

    /// Rotates the player's yaw matrix by the yaw index @a yaw with no pitch or roll.
    void rotateYawMtxByYaw(const s32* yaw);

    /// Applies the pending weapon throw state to the weapon the player is holding.
    void updateWeaponThrow();
    /// Equips a bow if the player has one available; @a x is forwarded to the bow setup.
    bool tryEquipBow(bool x);
    /// Equips a weapon if the player has one available.
    /// The body (0x7100888d24) has not been decompiled yet; only its signature is known.
    bool tryEquipWeapon();
    /// @return whether the dash button is being pressed or held.
    /// The body (0x710088d484) has not been decompiled yet; only its signature is known.
    bool isDashInputActive();
    /// Starts unequipping the weapon the player is holding.
    /// The body (0x710088a220) has not been decompiled yet; only its signature is known.
    void startUnequipWeapon();
    /// Updates the bow aiming, charging and shooting logic; @a x is forwarded to the setup.
    void updateBowAimChargeShoot(bool x);
    /// Rotates the player's yaw towards the direction the action wants to face.
    void rotateYawTowardsDir();
    /// Cancels a pending shield equip request when the player lands.
    void cancelShieldEquipOnLand();

    /// @return whether the player is surfing on the ground (i.e. the "in air" flag is clear).
    bool isSurfingOnGround() const;

    /// @return whether the player currently has a shield equipped.
    bool isShieldEquippedImpl();
    /// Makes the equipped shield visible on the player's model.
    void drawShield();
    /// Sheathes the shield the player is holding.
    void sheatheShield();

    /// @return whether the player has completely used up their stamina.
    bool isStaminaExhaustedImpl();
    /// @return the rate at which the player's armor scales the stamina a swim action consumes.
    f32 getArmorSwimStaminaRateMaybe();
    /// Consumes @a amount stamina for the current action.
    void decreaseStaminaForActionImpl(f32 amount);
    /// @return the movement speed multiplier from the player's status effects.
    f32 getStatusEffectSpeedImpl();
    /// Updates the jump stagger animation and vertical velocity while the player is jumping.
    void updateJumpStagger();
    /// Attaches the equipment actors created by CreatePlayerEquipActorMgr to the player's model.
    virtual void equipCreatedEquipmentActors();
    /// Picks and plays the idle/wait animation for the player's current state (on foot, on a
    /// horse, swimming, ...). Called every frame by the waiting actions.
    void updateWaitAS();

    /// @return the weapon equipped in @a slot, or null if there is none.
    Weapon* getWeapon(s32 slot);

    /// @return whether the horse call animation is playing on the upper body slot.
    bool isHorseCallASPlaying();
    /// @return whether the player is playing a bow shooting animation.
    bool isShootingBow();

    /// Resets the partial animation bind flags of the upper body slot and binds the default bones.
    void resetPartialAnimSlotBonesMaybe();
    /// Sets up the upper body partial animation bones for both hands.
    void setUpperBodyPartialBonesBothMaybe();
    /// Sets up the upper body partial animation bones for the left hand.
    void setUpperBodyPartialBonesLeftMaybe();
    /// Sets up the partial animation bones used while a weapon is held.
    void setWeaponPartialAnimBones();

    /// Plays @a name as an animation on the upper body slot 2, blending in over @a blend.
    void playSlot2AS(const char* name, f32 blend);

    /// Unequips the equipment the player is currently holding, playing the matching "unequip"
    /// animation. Used by actions that put the player into a pose the equipment conflicts with.
    void startUnequipItem();

    /// Cancels a bow charge, resetting the bow to its idle state.
    void cancelBowCharge();
    /// Resets the weapon throw state after a weapon was thrown or put away.
    void resetWeaponThrowState();

    /// Equips the weapon actor held by @a link in @a slot. The meaning of @a a and @a b is not
    /// known yet; the pickup actions pass true for both.
    void equipWeaponFromLink(s32 slot, ksys::act::BaseProcLink* link, bool a, bool b);

    /// Links the animations on slots 0 and 1 so that they share their frame ranges.
    void linkASSlots0And1();
    /// Synchronises the frames of the animations on slots 0 and 1.
    void syncASFramesSlots0And1();

    /// Sets the blend weights of the two sequences of the upper body slot.
    void setUpperBodyASBlendMaybe(f32 blend);

    /// Stops the face animation of layer 1.
    /// The body (0x7100855af8) has not been decompiled yet; only its signature is known.
    void stopFaceASLayer1();

    /// Indices into #mBoneAccessKeys that the partial animation code uses.
    enum BoneAccessKeyIdx : s32 {
        /// Bone the AS list is attached to and the root of every partial upper-body animation.
        BoneAccessKey_UpperBody = 0,
        /// Root bone the animation-driven root motion is applied to.
        BoneAccessKey_RootMotion = 1,
        /// Bone that keeps its base animation while a partial upper-body animation runs.
        BoneAccessKey_UpperBodyBase = 2,
        /// Bone of the weapon the player is holding.
        BoneAccessKey_Weapon = 4,
        /// Bone of the left arm.
        BoneAccessKey_LeftArm = 25,
        /// Bone that is animated additively together with the upper body.
        BoneAccessKey_UpperBodyAdd = 50,
    };

    /// The player's ragdoll and board physics container.
    PlayerRagdollPhysics* mRagdoll = nullptr;  // 0x1870

    u8 _1878[0x19f0 - 0x1878];  // 0x1878

    /// The bones of the player's model, looked up by name in init_ and indexed with
    /// #BoneAccessKeyIdx.
    gsys::BoneAccessKey mBoneAccessKeys[74];  // 0x19f0

    /// The player's orientation basis matrix; its third column is the direction the player faces.
    sead::Matrix34f mBasis;  // 0x1b18

    /// Rotation composed with #mYawMtx to build #mBasis.
    sead::Matrix33f mBasisRot;  // 0x1b48

    /// Rotation built from a fixed-point yaw index; composed with #mBasisRot into #mBasis.
    sead::Matrix33f mYawMtx;  // 0x1b6c

    u8 _1b90[0x1c68 - 0x1b90];  // 0x1b90

    /// The yaw index of the direction the player is currently facing.
    u32 mFacingYawIdx;  // 0x1c68

    u8 _1c6c[0x1c84 - 0x1c6c];  // 0x1c6c

    /// The yaw index of the direction towards the player's current target (e.g. a wall or ladder).
    u32 mTargetYawIdx;  // 0x1c84

    u8 _1c88[0x1cb0 - 0x1c88];  // 0x1c88

    /// The command the "do command" screen shows for the player, or -1 if no command is shown.
    s32 mDoCommand;  // 0x1cb0

    u8 _1cb4[0x1cbe - 0x1cb4];  // 0x1cb4

    /// State of the super jump charge: 0 while it is charging, 1 once it has completed.
    /// PlayerSuperJump resets it and PlayerNormal plays the super jump animation while it is set.
    u8 mSuperJumpChargeState;  // 0x1cbe

    u8 _1cbf[0x1cd4 - 0x1cbf];  // 0x1cbf

    /// Index of the character form used while the player is standing.
    s32 mStandingFormIndex;  // 0x1cd4
    /// Index of the character form used while the player is crouching.
    s32 mCrouchingFormIndex;  // 0x1cd8

    u8 _1cdc[0x1d04 - 0x1cdc];  // 0x1cdc

    /// Countdown timer that limits how often the player's equipment may change. drawWeapon and
    /// the actions that re-equip the player reset it to 15 frames.
    ksys::Timer mEquipmentChangeTimer;  // 0x1d04

    u8 _1d10[0x1d70 - 0x1d10];  // 0x1d10

    /// Timer for the just-avoid window the dodge and parry actions grant. The actions set it to
    /// 9999.0f while the action is active and back to 0.0f when they leave.
    ksys::Timer mJustAvoidTimer;  // 0x1d70

    u8 _1d7c[0x1ec0 - 0x1d7c];  // 0x1d7c

    /// Timer started by the jump actions and run down by updateTimers; while it is over the
    /// threshold, updateJumpStagger plays the jump stagger animation.
    ksys::Timer mJumpStaggerTimer;  // 0x1ec0

    u8 _1ecc[0x1ffc - 0x1ecc];  // 0x1ecc

    /// Temporary extra life (in quarter hearts) granted by foods and elixirs.
    s32 mExtraLife;  // 0x1ffc

    u8 _2000[0x207f - 0x2000];  // 0x2000

    /// Set while the player is swimming up a waterfall.
    bool mWaterFallActive;  // 0x207f

    u8 _2080[0x2098 - 0x2080];  // 0x2080

    /// Stamina auto-recover rate applied while the player sits; driven by the SitWait action's
    /// AutoRecoverRate parameter and reset to the default of 1.0 when the action leaves.
    f32 mStaminaAutoRecoverRate;  // 0x2098

    u8 _209c[0x20bc - 0x209c];  // 0x209c

    /// Speed the player climbs a waterfall at.
    ksys::VFRValue mWaterFallClimbSpeed;  // 0x20bc

    /// Initial value of #mWaterFallClimbSpeed, stored by the actions that drive it. The animation
    /// speed scaling compares the current value against it.
    f32 mWaterFallClimbSpeedInit;  // 0x20c8

    u8 _20cc[0x20f0 - 0x20cc];  // 0x20cc

    /// Distance to the end of the waterfall at which the climb ends.
    f32 mWaterFallEndDistance;  // 0x20f0

    u8 _20f4[0x4];  // 0x20f4

    /// Mass of the actor the player is currently carrying; used as the value of AS object 25.
    f32 mCarriedActorMass;  // 0x20f8
    /// Volume of the main rigid body of the actor the player is currently carrying.
    f32 mCarriedActorVolume;  // 0x20fc

    u8 _2100[0x4];  // 0x2100

    /// Blend weight that switchToAnimSequenceMaybe stores for the slot 0 animation that updateAS
    /// starts on slot 1.
    f32 mSwitchASBlend;  // 0x2104

    u8 _2108[0x211c - 0x2108];  // 0x2108

    /// Y offset that postCalc adds to the player's matrix translation. preCalc moves it back to
    /// zero every frame and the landing actions clear it on enter.
    f32 mMtxOffsetY;            // 0x211c
    u8 _2120[0x2160 - 0x2120];  // 0x2120

    /// Position of the wall the player last hit.
    sead::Vector3f mWallHitPos;  // 0x2160

    u8 _216c[0x2550 - 0x216c];  // 0x216c

    PlayerDamageStatus mDamageStatus;  // 0x2550

    // 0x2690: the player-specific status before the ride information has not been decompiled yet.
    u8 _2690[0x26b0 - 0x2690];  // 0x2690

    /// Ride information for the horse the player is riding. It attaches the player to the mount
    /// and detaches them again when they get off.
    RideInfo mRideInfo;  // 0x26b0

    u8 _29a8[0x29b0 - 0x29a8];  // 0x29a8

    /// Whether the player may currently act on the attention system's target. The attention
    /// system polls this flag to decide whether to offer the target's action.
    bool mTargetActionEnabled;  // 0x29b0

    u8 _29b1[0x2c28 - 0x29b1];  // 0x29b1

    /// Link to the paraglider actor the player holds while gliding. The actions put it to sleep
    /// while the player is on the ground and wake it up again when the paraglider is needed.
    ksys::act::BaseProcLink mParagliderLink;  // 0x2c28

    /// Link to the sand seal board the player is standing on while wakeboarding.
    ksys::act::BaseProcLink mWakeBoardLink;  // 0x2c38

    u8 _2c48[0x2c78 - 0x2c48];  // 0x2c48

    /// Link to the Rito hero's soul actor, i.e. the actor that performs Revali's Gale.
    /// PlayerSuperJumpCharge moves it to the player once the charge has completed; the actions
    /// that dismiss the champion abilities send it the "change to exit" message the hero soul
    /// AIs react to.
    ksys::act::BaseProcLink mRitoHeroSoulLink;  // 0x2c78

    u8 _2c88[0x2ec0 - 0x2c88];  // 0x2c88
};
KSYS_CHECK_SIZE_NX150(Player, 0x2ec0);

/// Returns the slot index of the player's equipped shield. The original implementation always
/// returns 1.
s32 getPlayerShieldSlotIndex(Player* player);

/// Returns the slot index of the player's equipped sword. The original implementation always
/// returns 0.
s32 getPlayerSwordSlotIndex(Player* player);

/// Empty hooks called at the end of a player action's calc_ and leave_ while the player is
/// riding a horse (guarded by Player::isRidingHorse()). The original functions have no body, so
/// the names are inferred from their call sites.
void onHorseRideActionCalc(Player* player);
void onHorseRideActionLeave(Player* player);

/// @return whether the chemical element effect is currently active on @a player.
/// The body (0x710084cf74) has not been decompiled yet; only its signature is known.
bool isChemicalElementEffectActive(Player* player);

}  // namespace uking::act
