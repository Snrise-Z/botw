#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Color4f;
class ControllerBase;
}  // namespace sead

namespace uking::act {
class PlayerRagdollPhysics;
}  // namespace uking::act

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;

/// Interface used to access the player actor from systems that must not depend on the player
/// classes. The concrete implementation is provided by the player actor.
///
/// uking::act::IPlayer declares this same interface (both are the object PlayerBase embeds at
/// offset 0xc38), so keep the two declarations in sync.
///
/// The virtual functions below are declared in vtable order; the names are the names the player
/// actor uses for its implementations (PlayerBase).
class PlayerLink {
public:
    virtual bool getActorViaAccessor(ActorLinkConstDataAccess* accessor);

    /// Returns the controller the player's input is read from, or null if there is none.
    virtual sead::ControllerBase* getControllerBaseMaybe();

    // The player actor's implementations of these three are empty stubs and nothing in the
    // decompiled code calls them; the names are a guess based on the event system being the main
    // user of the interface.
    virtual void onEventStart();
    virtual void onEventEnd();
    virtual void onEventCancel();

    virtual void getSwordNameOrDefault(sead::BufferedSafeString* out);
    virtual void getShieldNameOrDefault(sead::BufferedSafeString* out);
    virtual void getBowNameOrDefault(sead::BufferedSafeString* out);
    virtual void getArmorNameOrDefault(s32 slot, sead::BufferedSafeString* out);

    /// Returns the equipment actor for the given slot, or null if it does not exist.
    virtual Actor* getEquippedSword() const;
    virtual Actor* getEquippedShield() const;
    virtual Actor* getEquippedBow() const;
    virtual Actor* getArmorActor() const;

    virtual uking::act::PlayerRagdollPhysics* getRagdollPhysics() const;
    virtual const uking::act::PlayerRagdollPhysics* getRagdollPhysicsConstMaybe() const;

    /// Returns the horse the player is riding, or null if there is none.
    virtual Actor* getHorseActor() const;
    /// Returns the number of arrows the player currently has equipped.
    virtual s32 getEquippedArrowCount() const;

    /// Returns whether the player is riding a horse. The player's implementation of this virtual
    /// is a stub that always returns false in the original.
    virtual bool isRidingHorseMaybe() const;

    virtual bool isRiding() const;
    virtual bool isDashing() const;
    virtual bool isAirborneAction() const;
    /// Returns whether the player is standing on ground that allows an event to start.
    virtual bool isGroundForEvent() const;

    virtual bool isSubjectiveView() const;
    virtual bool isSquatting() const;
    virtual bool isChargingBow() const;
    virtual bool isBowEquipmentType() const;
    virtual bool isSwimming() const;
    virtual bool isParagliderOut() const;
    virtual bool isKokkoGlide() const;
    virtual bool isCarrying() const;
    virtual bool isOnLadder() const;
    virtual bool isCutShieldRide() const;
    virtual bool isClimbingWaterFall() const;

    /// Returns the height of the waterfall the player is currently climbing.
    virtual f32 getWaterFallClimbHeightMaybe() const;

    virtual void updateArmorEffects();
    virtual bool isRidingWeaponOrItemActionMaybe() const;
    virtual f32 getDeltaFrame() const;
    virtual bool isJumpButtonTrig() const;
    virtual bool isJumpButtonHold() const;
    virtual bool isRideAButtonReleaseMaybe() const;
    virtual bool isRideLButtonReleaseMaybe() const;
    virtual bool isDismountRequested() const;
    virtual bool isInAirAfterLeavingMountMaybe() const;
    virtual bool isInDeadState() const;
    virtual void getRiddenMotorcycleVec1178AndFlag();
    virtual bool isGuardianTargetingPlayerMaybe() const;
    virtual bool isIndoor() const;
    virtual bool isInIndoorPaletteArea() const;
    virtual bool isInNoMotorcycleIndoorArea() const;

    virtual void setExtraDamage(s32 damage);
    virtual void decreaseStaminaPerSecond();
    virtual void decreaseStaminaForAction();
    virtual void resetEnergyAutoRecoverInvalidTime();
    virtual bool isStaminaExhausted() const;
    virtual bool isLifeZero() const;
    virtual bool stillAlive() const;
    virtual bool isDyingOrRespawning() const;
    virtual bool isRespawnFadedOutMaybe() const;
    virtual bool canReviveWithFairy() const;
    virtual bool isHanging() const;
    virtual bool isClimbing() const;

    /// Returns the amount of stamina jumping off a climb costs.
    virtual f32 getClimbJumpEnergyRate() const;

    virtual void requestDisableHeadLookAt();
    virtual void showRainSlipperyWallTip();
    virtual void showCannotGoAnyFarther();
    virtual void showCannotGoAnyFarther2();
    virtual bool shouldReleaseClimbMaybe() const;
    virtual bool isInFireContact() const;
    virtual bool isEnergyBelowTiredValue() const;
    virtual bool isRestartPosUpdatedThisFrame() const;

    virtual sead::Vector3f& getPlayerPosForPostCalc();
    virtual Actor* getActorDirect();
    virtual void requestAlignToRiderAttachBone();

    virtual f32 getQuietnessEffectValue() const;
    virtual sead::Color4f& getDamageColor();
    virtual f32 getModelOpacity() const;
    virtual f32 getWarpEffectValue() const;
    virtual f32 getChemicalIceRatio() const;
    virtual bool isInUpdraft() const;

    virtual void setPlayerStateToUnequipAndWait();
    virtual s32 getCharacterFormIdx() const;
    virtual s32 getCrouchingCharacterFormIdx() const;

    /// Returns the player actor, or null if it no longer exists.
    virtual Actor* getPlayer();
};
KSYS_CHECK_SIZE_NX150(PlayerLink, 0x8);

}  // namespace ksys::act
