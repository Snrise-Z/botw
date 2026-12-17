#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Color4f;
class ControllerBase;
}  // namespace sead

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

class PlayerRagdollPhysics;

/// Interface through which the rest of the game accesses the player without depending on
/// PlayerBase.
///
/// This is the same interface as ksys::act::PlayerLink: the player actor embeds an object with this
/// vtable at offset 0xc38 and ActorSystem hands it out as an IPlayer. The declarations below mirror
/// ksys::act::PlayerLink exactly (same vtable order, names and signatures), so the two classes stay
/// interchangeable.
class IPlayer {
public:
    virtual bool getActorViaAccessor(ksys::act::ActorLinkConstDataAccess* accessor);
    virtual sead::ControllerBase* getControllerBaseMaybe();
    virtual void onEventStart();
    virtual void onEventEnd();
    virtual void onEventCancel();

    virtual void getSwordNameOrDefault(sead::BufferedSafeString* out);
    virtual void getShieldNameOrDefault(sead::BufferedSafeString* out);
    virtual void getBowNameOrDefault(sead::BufferedSafeString* out);
    virtual void getArmorNameOrDefault(s32 slot, sead::BufferedSafeString* out);

    virtual ksys::act::Actor* getEquippedSword() const;
    virtual ksys::act::Actor* getEquippedShield() const;
    virtual ksys::act::Actor* getEquippedBow() const;
    virtual ksys::act::Actor* getArmorActor() const;

    virtual PlayerRagdollPhysics* getRagdollPhysics() const;
    virtual const PlayerRagdollPhysics* getRagdollPhysicsConstMaybe() const;

    virtual ksys::act::Actor* getHorseActor() const;
    virtual s32 getEquippedArrowCount() const;
    virtual bool isRidingHorseMaybe() const;
    virtual bool isRiding() const;
    virtual bool isDashing() const;
    virtual bool isAirborneAction() const;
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
    virtual ksys::act::Actor* getActorDirect();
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

    virtual ksys::act::Actor* getPlayer();
};
KSYS_CHECK_SIZE_NX150(IPlayer, 0x8);

}  // namespace uking::act
