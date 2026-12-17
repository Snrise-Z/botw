#pragma once

#include <prim/seadSafeString.h>

namespace sead {
class ControllerBase;
}

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;

/// Interface used to access the player actor from systems that must not depend on the player
/// classes. The concrete implementation is provided by the player actor. The virtuals that have a
/// caller in this repo are named after the PlayerBase/Player overrides they dispatch to; the rest
/// are named from the concrete implementation's vtable and are provisional because nothing here
/// calls them.
class PlayerLink {
public:
    virtual bool getActorViaAccessor(ActorLinkConstDataAccess* accessor);

    /// Returns the controller the player's input is read from, or null if there is none.
    virtual sead::ControllerBase* getControllerBaseMaybe();
    virtual void getPlayerNameOrDefault();
    virtual void getHorseNameOrDefault();
    virtual void getPlayerModelNameOrDefault();
    virtual void getSwordNameOrDefault(sead::BufferedSafeString* out);
    virtual void getShieldNameOrDefault(sead::BufferedSafeString* out);
    virtual void getBowNameOrDefault(sead::BufferedSafeString* out);
    virtual void getArmorNameOrDefault(s32 slot, sead::BufferedSafeString* out);
    virtual void getEquippedSword();
    virtual void getEquippedShield();
    virtual void getEquippedBow();
    virtual void getArmorActor();
    virtual void getRagdollPhysics();
    virtual void getRagdollPhysicsConstMaybe();
    virtual void getHorseActor();
    virtual void getEquippedArrowCount();
    virtual void getRiddenHorseGear();

    virtual bool isRiding() const;
    virtual bool isDashing() const;
    virtual bool isAirborneAction() const;
    /// Returns whether the player is standing on ground that allows an event to start.
    virtual bool isGroundForEvent() const;

    virtual void isSubjectiveView();
    virtual void isSquatting();
    virtual void isChargingBow();
    virtual void isBowEquipmentType();
    virtual void isSwimming();
    virtual void isParagliderOut();
    virtual void isKokkoGlide();
    virtual void isCarrying();
    virtual void isOnLadder();
    virtual void isCutShieldRide();
    virtual void isClimbingWaterFall();
    virtual void getWaterFallClimbHeight();
    virtual void updateArmorEffects();
    virtual void isRidingWeaponOrItemActionMaybe();
    virtual void getDeltaFrame();
    virtual void isJumpButtonTrig();
    virtual void isJumpButtonHold();
    virtual void isRideAButtonReleaseMaybe();
    virtual void isRideLButtonReleaseMaybe();
    virtual void isDismountRequested();
    virtual void isInAirAfterLeavingMountMaybe();
    virtual void isInDeadState();
    virtual void getRiddenMotorcycleVec1178AndFlag();
    virtual void isGuardianTargetingPlayerMaybe();
    virtual void isIndoor();
    virtual void isInIndoorPaletteArea();
    virtual void isInNoMotorcycleIndoorArea();
    virtual void setExtraDamage();
    virtual void decreaseStaminaPerSecond();
    virtual void decreaseStaminaForAction();
    virtual void resetEnergyAutoRecoverInvalidTime();
    virtual void isStaminaExhausted();
    virtual void isLifeZero();
    virtual void stillAlive();
    virtual void isDyingOrRespawning();
    virtual void isRespawnFadedOutMaybe();
    virtual void canReviveWithFairy();
    virtual void isHanging();
    virtual void isClimbing();
    virtual void getClimbJumpEnergyRate();
    virtual void requestDisableHeadLookAt();
    virtual void showRainSlipperyWallTip();
    virtual void showCannotGoAnyFarther();
    virtual void showCannotGoAnyFarther2();
    virtual void shouldReleaseClimbMaybe();
    virtual void isInFireContact();
    virtual void isEnergyBelowTiredValue();
    virtual void isRestartPosUpdatedThisFrame();
    virtual void getPlayerPosForPostCalc();
    virtual void getXluZPrePassId();
    virtual void requestAlignToRiderAttachBone();
    virtual void getQuietnessEffectValue();
    virtual void getDamageColor();
    virtual void getXluAlpha();
    virtual void getWarpEffectValue();
    virtual void getChemicalIceRatio();
    virtual void isInUpdraft();
    virtual void setPlayerStateToUnequipAndWait();
    virtual void getCharacterFormIdx();
    virtual void getCrouchingCharacterFormIdx();

    /// Returns the player actor, or null if it no longer exists.
    virtual Actor* getPlayer();
};

}  // namespace ksys::act
