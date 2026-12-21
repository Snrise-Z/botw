#pragma once

#include <container/seadSafeArray.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/System/Timer.h"

namespace sead {
class Controller;
class ControllerBase;
class Heap;
}  // namespace sead

namespace ksys {
namespace phys {
class RigidBody;
}
}  // namespace ksys

namespace ksys::act {
class ActorLinkConstDataAccess;
class BaseProc;
class BaseProcAccessor;
}  // namespace ksys::act

namespace uking {
class ReplayableController;
}  // namespace uking

namespace uking::act {

class PlayerRagdollPhysics;

// TODO
class PlayerBase : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(PlayerBase, ksys::act::Actor)
public:
    // FIXME: name for x and name+type for y
    void switchEquipment(const sead::SafeString& slot, int frames, int x = -1,
                         const uintptr_t& y = {});

    /// Extra energy/life of the player referenced by the accessor (0 if there is no player).
    static s32 getExtraEnergy(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getExtraLife(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// The weapon bonus rate of the player referenced by the accessor (1 if there is no player).
    static f32 getWeaponBonusRate(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Sets the transform of the player referenced by the accessor.
    static void setMtx(const ksys::act::ActorLinkConstDataAccess& accessor,
                       const sead::Matrix34f& mtx);

    /// Sets the extra energy/life of the player referenced by the accessor.
    static void setExtraEnergy(const ksys::act::ActorLinkConstDataAccess& accessor, f32 energy);
    static void setExtraLife(const ksys::act::ActorLinkConstDataAccess& accessor, f32 life);

    /// Clears the player's status effects and refills their stamina/life if the corresponding
    /// event is active.
    /// @return whether the player was found and the event was active.
    static bool clearStatusEffectsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    refillStaminaIfEventActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool refillLifeIfEventActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// The actor for the equipment (weapon, bow or shield) the player is currently holding,
    /// or null if there is none.
    static ksys::act::BaseProc*
    getHeldEquipmentActorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    // FIXME: name for x
    void setExtraLife(s32 extra_life, f32 x);

    static bool isRidingSandSeal(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool getSandSealActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                 ksys::act::BaseProcAccessor* out);
    static bool isPullSwordFailingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isCutReverseActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isCutTurnActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the player referenced by @a accessor has the "attached to target actor"
    /// flags set.
    static bool
    checkAttachedTargetActorFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Marks the player referenced by @a accessor as having reserved a parashawl (glider) start.
    /// @return whether the player was found.
    /// The body (0x710084da70) has not been decompiled yet; only its signature is known.
    static bool reserveParashawlStart(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether player control is active for the player referenced by @a accessor, i.e. it
    /// has not been taken away by an event or a cutscene.
    static bool isPlayerControlActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the player referenced by @a accessor is dying or respawning.
    /// The body (0x710084efc0) has not been decompiled yet; only its signature is known.
    static bool isDyingOrRespawning(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// The player's fire resistance level.
    s32 getFireResistantLevel();

    /// Returns whether the player is riding the Master Cycle Zero.
    bool isRidingMotorcycle();

    /// Returns how exhausted the player's stamina is: 2 when the stamina is used up, 1 when it is
    /// below the tired threshold, and 0 otherwise. A negative @a threshold uses the current
    /// maximum stamina to pick the threshold.
    /// The body (0x710084acf0) has not been decompiled yet; only its signature is known.
    s32 getStaminaTiredState(f32 threshold) const;

    /// Returns whether the player can use a remote bomb (round or square).
    bool checkCanUseRemoteBomb();
    /// Returns whether the player can use a rune such as Cryonis or Stasis.
    bool checkCanUseRuneCommon();
    /// Returns whether the player can use the Magnesis rune.
    bool checkCanUseMagnesis();
    /// Returns whether the player can use the camera rune.
    bool checkCanUseCamera();
    /// Returns whether the player can use the amiibo rune.
    bool checkCanUseAmiibo();
    /// Returns whether the player can use the master cycle zero rune.
    bool checkCanUseMotorcycle();

    /// Returns the equipment type name of the given equipment slot. The name is used as the
    /// value of the "equipment type" fields such as mEquipmentTypeName.
    sead::SafeString& getEquipmentTypeName(s32 slot);

    /// Returns whether any of the player's armor slots is empty.
    static bool isAnyArmorSlotEmpty(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is wearing a dyed armor.
    /// (Named "Equiped" in the original.)
    static bool isEquipedDyedArmor(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns the number of equipped armors that can be dyed.
    static s32
    getNumEquippedDyeableArmorsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the armor in the given slot is part of the @a series_type armor series.
    static bool isArmorSeriesInSlotMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                         u32 slot, void* series_type);
    /// Returns whether the player is wearing a full armor series set.
    static bool isFullArmorSeriesSetMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Writes the player's armor series type to @a out.
    static void getArmorSeriesType(const ksys::act::ActorLinkConstDataAccess& accessor,
                                   sead::SafeStringBase<char>* out);
    /// Writes the player's mask type to @a out.
    static void getMaskType(const ksys::act::ActorLinkConstDataAccess& accessor,
                            sead::SafeStringBase<char>* out);
    /// Returns the player's ancient attack rate (1.0 if there is no player).
    static f32 getAncientAttackRate(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is standing on ground that the foot can cross.
    static bool isBgCrossFoot(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is standing on ground that the foot can slide across.
    static bool isBgCrossSlideFoot(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is sliding down a slope.
    static bool isSlopeSliding(const ksys::act::ActorLinkConstDataAccess& accessor);

    // Player state queries. These are static helpers that operate on the player referenced by the
    // accessor, unlike the same-named virtual methods below which operate on `this`.
    static bool isWearingNoUpperArmor(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isWearingNoArmor(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSwimming(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isRidingHorse(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isGroundForEvent(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isClimbingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player referenced by the accessor is clinging to a wall (as opposed to
    /// climbing it or standing on a ladder); this state suspends controller-driven movement.
    static bool isClingingToWallMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isOnLadderMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isInAirMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSuperJumping(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isParagliderOut(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSquattingStillMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isWaterDivingJumpActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isInWater(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isOnRaft(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isWaterFallActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isLargeDamageActive(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isShieldSurfing(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player referenced by @a accessor is currently in the bow shoot state.
    static bool isInBowShootState(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is charging an attack (0x710084f030).
    static bool isDoingChargeAttack(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player's spin attack is active (0x710084e8a8).
    static bool isSpinAttackActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is shield riding on the ground.
    static bool isShieldRideOnGround(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the ground the player is standing on does not damage the shield.
    static bool isNoShieldDamageFloor(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isOnIceMakerBlock(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool runeMgrCheckCanUseStasis(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool runeMgrCheckCanUseSquareBomb(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool runeMgrCheckCanUseRoundBomb(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player referenced by the accessor is pressing the X button to call the
    /// horse. The body (0x710084ef78) has not been decompiled yet; only its signature is known.
    static bool checkControllerX(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the player referenced by @a accessor is in a damage or death action.
    static bool
    isDamageOrDeathActionActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the player referenced by the accessor can start the just-avoid slow motion.
    static bool canStartJustAvoidSlowMotion(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Requests a just-avoid for the player referenced by the accessor. @a slow_time_requested
    /// becomes the value of the player's slow time request flag, @a token names the animation the
    /// flurry rush should use, and @a attacker is the actor whose attack is being avoided.
    static void requestJustAvoidMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                      bool slow_time_requested, void* token,
                                      ksys::act::BaseProc* attacker);

    /// Sets the matrix that the player will be placed at on the next frame (used for warps).
    void setNewPlayerMtx(const sead::Matrix34f& mtx);

    // Non-virtual helpers implemented in this file.
    void clearSlowTimeRequester();
    bool getSlowTimeRequesterLink(ksys::act::BaseProcLink* out) const;
    void addPendingLifeDelta(s32 delta);
    void addPendingLifeDeltaMaxLife();
    void addPendingStaminaDeltaPerFrame(f32 delta, bool ignore_slow_time);
    void addStaminaDelta(f32 delta);
    void requestAlignToRiderAttachBoneViaIPlayer();
    void cancelRunesAndItemsForEvent();
    bool canStartEvent();
    s32 getAttackCutType();
    void clearStatusEffectValues(bool keep_extra_life_and_energy);
    void setItemVel(s32 rate, f32 time);
    void setItemSwimVel(s32 rate, f32 time);
    void setItemClimbVel(s32 rate, f32 time);
    void setExtraEnergy(f32 energy, f32 time);
    void setItemAttack(s32 rate, f32 time);
    void setItemDefence(s32 rate, f32 time);
    void setItemHotLevelAdd(s32 rate, f32 time);
    void setItemColdResistLevelAdd(s32 rate, f32 time);
    void setItemBurnLevelAdd(s32 rate, f32 time);
    void setItemFreezeLevelAdd(s32 rate, f32 time);
    void setItemElectricLevelAdd(s32 rate, f32 time);
    void setItemLightningLevelAdd(s32 rate, f32 time);
    void setItemNoise(s32 rate, f32 time);
    void setWarpEffectValue(f32 value);

    /// Sets the player referenced by the accessor to the unequip-and-wait state.
    /// @return whether the player was found and the state was set.
    static bool setPlayerStateToUnequipAndWait(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Stores the restart position and Y angle used when the player is restarted.
    static bool setRestartBuf(const ksys::act::ActorLinkConstDataAccess& accessor, void* pos,
                              f32 angle);

    /// Prevents the player referenced by the accessor from being revived for a while.
    static bool forbidComebackMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns how far the player referenced by the accessor has charged their bow (1.0 if no
    /// player is referenced).
    static f32 getArrowChargeRate(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the slow rate applied to the bow of the player referenced by the accessor while the
    /// bow is being readied (1.0 if no player is referenced).
    static f32 getBowSlowRateDiam(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// The actor attached to the player's climb physics, or null if there is none.
    static bool getAttachedTargetActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                       ksys::act::BaseProcAccessor* out);
    /// Writes the name of the actor that last dealt damage to the player to @a out.
    static bool getLastDamageAttacker(const ksys::act::ActorLinkConstDataAccess& accessor,
                                      sead::BufferedSafeString* out);
    /// Returns whether @a actor is the sand seal the player is riding.
    static bool isRidingThisSandSeal(const ksys::act::ActorLinkConstDataAccess& accessor,
                                     ksys::act::Actor* actor);
    /// Returns whether the weapon the player is holding hit an enemy.
    static bool isMainWeaponHitEnemy(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is touching a "RemainsFire" actor.
    static bool isTouchingRemainsFireMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Writes the player's enemy team name to @a out.
    static void getEnemyTeam(const ksys::act::ActorLinkConstDataAccess& accessor,
                             sead::SafeStringBase<char>* out);
    /// Returns whether the player's bow aim camera is active.
    static bool isBowAimCameraActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isFireHeroActive(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isRideJumpingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isGettingOffHorseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isGuidedMoveActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    isHorseGetOffPastThresholdMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isShieldOrBoardSurfingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is in the ladder-like step-climbing AI action.
    static bool isClimbingStep(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isCameraChaseBlocked(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDiveMoveActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSubjectViewActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the telescope rune scope is active.
    static bool isRuneScopeActive(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isNoStandSquat(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    setGuardianTargetingPlayerMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isHitRoof(const ksys::act::ActorLinkConstDataAccess& accessor);

    // Stop timer parameters read from the player's GParamList. They return 0 (or 1 for the
    // impulse count limits) when there is no player.
    static f32 getStopTimerReloadTime(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getStopTimerBlowAngle(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getStopTimerBlowSpeedLimit(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32
    getStopTimerImpulseMaxCountSmallSword(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32
    getStopTimerImpulseMaxCountLargeSword(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32
    getStopTimerImpulseMaxCountSpear(const ksys::act::ActorLinkConstDataAccess& accessor);

    // Actor's virtuals occupy the first slots of the vtable. The remaining slots are declared here
    // (in vtable order) so that virtual calls through a PlayerBase land on the same slots as in the
    // original. The names up to and including updateWeaponsDamage are the DynamicActor/CombatActor
    // virtuals those slots point at (CombatActor::equipWeapon is called equipWeaponToSlot here
    // because PlayerBase already has an equipWeapon at 0x858); the rest are PlayerBase's own
    // virtuals.
    virtual f32 getFallHighestPosY();                                                // 0x4a0
    virtual void clearElementState(u32 state);                                       // 0x4a8
    virtual void clearAllElementStates();                                            // 0x4b0
    virtual bool hasElementState(u32 state);                                         // 0x4b8
    virtual bool hasAnyElementState();                                               // 0x4c0
    virtual f32 getIceBreakDamageRatio();                                            // 0x4c8
    virtual bool isIceBreakableByAtk();                                              // 0x4d0
    virtual bool isElecCancelableByAtk();                                            // 0x4d8
    virtual void initLife();                                                         // 0x4e0
    virtual bool createDamageMgr(sead::Heap* heap);                                  // 0x4e8
    virtual void destroyDamageMgr();                                                 // 0x4f0
    virtual void* getElementState(u32 state);                                        // 0x4f8
    virtual void calcDamage();                                                       // 0x500
    virtual void updateMtxFromControllerMaybe();                                     // 0x508
    virtual bool isForceSmallRagdoll();                                              // 0x510
    virtual bool isEquippedWeaponPreparedMaybe();                                    // 0x518
    virtual void equipWeaponToSlot();                                                // 0x520
    virtual void getArrowName();                                                     // 0x528
    virtual bool isGuard();                                                          // 0x530
    virtual bool isGuardJust();                                                      // 0x538
    virtual s32 getBaseAtkPower();                                                   // 0x540
    virtual bool usesHorseRiderParams();                                             // 0x548
    virtual bool hasAnyWeaponAttackInfo();                                           // 0x550
    virtual bool isAnyWeaponGuarding();                                              // 0x558
    virtual bool isAnyWeaponGuardJust();                                             // 0x560
    virtual bool hasWatchmanEquipWeapon();                                           // 0x568
    virtual void createInitialWeapons();                                             // 0x570
    virtual void getEquipItemParamName();                                            // 0x578
    virtual void updateWeaponsDamage();                                              // 0x580
    virtual bool isRidingHorse();                                                    // 0x588
    virtual bool isDashing();                                                        // 0x590
    virtual bool isBowEquipmentType();                                               // 0x598
    virtual void isReloadingOrChargingOrShootingBow();                               // 0x5a0
    virtual void isPlayingWeaponThrowChargeOrThrowAS();                              // 0x5a8
    virtual void isPlayingWeaponThrowAS();                                           // 0x5b0
    virtual void isPlayingHorseBowEndUpperAS();                                      // 0x5b8
    virtual bool isBowChargeActive();                                                // 0x5c0
    virtual void isHangingOnWall();                                                  // 0x5c8
    virtual bool isClimbing();                                                       // 0x5d0
    virtual bool isOnLadder();                                                       // 0x5d8
    virtual bool isSwimming();                                                       // 0x5e0
    virtual void isSwimDashActive();                                                 // 0x5e8
    virtual bool isDiveMoveActive();                                                 // 0x5f0
    virtual void isWaterFallActive();                                                // 0x5f8
    virtual f32 getWaterFallTargetY();                                               // 0x600
    virtual bool isShieldRide_();                                                    // 0x608
    virtual bool isParagliderOut();                                                  // 0x610
    virtual void isParagliderLanding();                                              // 0x618
    virtual void isKokkoGlideActive();                                               // 0x620
    virtual bool isCutShieldRide();                                                  // 0x628
    virtual bool isNoShieldDamageFloor();                                            // 0x630
    virtual bool isSquatting();                                                      // 0x638
    virtual bool isInAir();                                                          // 0x640
    virtual void isCaught();                                                         // 0x648
    virtual void isSubjectiveView();                                                 // 0x650
    virtual void isGrabPouchUpperASActive();                                         // 0x658
    virtual void isDyingOrRespawning();                                              // 0x660
    virtual void isBlownOffOrDying();                                                // 0x668
    virtual void isRespawnFadedOutMaybe();                                           // 0x670
    virtual void isLargeDamageBlownOff();                                            // 0x678
    virtual bool isInIndoorMaybe();                                                  // 0x680
    virtual bool isIndoor();                                                         // 0x688
    virtual bool isInIndoorPaletteArea();                                            // 0x690
    virtual bool isInNoMotorcycleIndoorArea();                                       // 0x698
    virtual bool isCameraChaseBlocked();                                             // 0x6a0
    virtual void isMasterSwordEquipped();                                            // 0x6a8
    virtual bool isGroundContactState6Maybe();                                       // 0x6b0
    virtual bool isInWaterFallZoneMaybe();                                           // 0x6b8
    virtual void armorEffectHasWakeWindEffect();                                     // 0x6c0
    virtual bool isDamageStatusBit3Or8Maybe();                                       // 0x6c8
    virtual bool hasDamageStatusMaybe();                                             // 0x6d0
    virtual bool isDamageStatusBit9Maybe();                                          // 0x6d8
    virtual bool isRestartPosUpdatedThisFrame();                                     // 0x6e0
    virtual bool isInAirAfterLeavingMountMaybe();                                    // 0x6e8
    virtual void isInPlayerDeadAI();                                                 // 0x6f0
    virtual bool getRiddenMotorcycleVec1178AndFlag(sead::Vector3f* out);             // 0x6f8
    virtual bool isDoingChargeAttack();                                              // 0x700
    virtual bool isPlayingWeaponEquipAS();                                           // 0x708
    virtual bool isPlayingItemEquipOrBombReadyAS();                                  // 0x710
    virtual bool isHoldingKatana();                                                  // 0x718
    virtual void releaseCarriedObject(bool x);                                       // 0x720
    virtual void stopSlowTime();                                                     // 0x728
    virtual bool isLifeOrStaminaBelowMaybe();                                        // 0x730
    virtual f32 getWeaponBonusRate();                                                // 0x738
    virtual f32 getAncientAttackRate();                                              // 0x740
    virtual f32 getWeaponBrakeRate();                                                // 0x748
    virtual s32 getUpperUseMantleType();                                             // 0x750
    virtual f32 getTemperature();                                                    // 0x758
    virtual f32 getBoneAttackRate();                                                 // 0x760
    virtual bool isJumpButtonTrig();                                                 // 0x768
    virtual bool isJumpButtonHold();                                                 // 0x770
    virtual bool isRideAButtonRelease();                                             // 0x778
    virtual bool isRideLButtonRelease();                                             // 0x780
    virtual bool isAlwaysActiveMaybe();                                              // 0x788
    virtual bool isChargingBowMaybe();                                               // 0x790
    virtual bool isReloadingOrChargingBow();                                         // 0x798
    virtual const sead::Vector3f& getAimDir();                                       // 0x7a0
    virtual const sead::Vector3f& getPosCopyMagnesis3Maybe();                        // 0x7a8
    virtual const sead::Vector3f& getAimBasePos();                                   // 0x7b0
    virtual sead::Vector3f& getPosCopy2();                                           // 0x7b8
    virtual f32 getEquippedBowLength();                                              // 0x7c0
    virtual bool isPosCopy2ValidMaybe();                                             // 0x7c8
    virtual sead::Vector3f& getPosCopy3();                                           // 0x7d0
    virtual sead::Vector3f& getPosCopy4();                                           // 0x7d8
    virtual sead::Vector3f& getPosCopy5();                                           // 0x7e0
    virtual sead::Vector3f& getPosCopy6();                                           // 0x7e8
    virtual bool isPosCopy3ValidMaybe();                                             // 0x7f0
    virtual sead::Vector3f& getPosCopy7();                                           // 0x7f8
    virtual bool isItemOrBombStartASPlaying();                                       // 0x800
    virtual bool isItemStartASPlaying();                                             // 0x808
    virtual bool getClimbMoveAngle(f32* out_angle);                                  // 0x810
    virtual void setPosCopy2ValidMaybe();                                            // 0x818
    virtual bool isAlwaysFalseMaybe();                                               // 0x820
    virtual bool getLadderMoveAngle(f32* out_angle);                                 // 0x828
    virtual bool isGroundForEvent();                                                 // 0x830
    virtual PlayerRagdollPhysics* getRagdollPhysics();                               // 0x838
    virtual PlayerRagdollPhysics* getRagdollPhysicsConst();                          // 0x840
    virtual sead::Vector3f& getPosCopy8();                                           // 0x848
    virtual void switchEquipmentForEvent(const sead::SafeString& slot, int frames);  // 0x850
    virtual void equipWeapon();                                                      // 0x858
    virtual bool isWeaponEquipped();                                                 // 0x860
    virtual bool isShieldEquipped();                                                 // 0x868
    virtual bool isBowEquipped();                                                    // 0x870
    virtual s32 getWeaponType();                                                     // 0x878
    virtual void getArmorNameOrDefault(s32 slot, sead::BufferedSafeString* out);     // 0x880
    virtual ksys::act::Actor* getEquippedSword();                                    // 0x888
    virtual ksys::act::Actor* getEquippedShield();                                   // 0x890
    virtual ksys::act::Actor* getEquippedBow();                                      // 0x898
    virtual ksys::act::Actor* getArmorActor();                                       // 0x8a0
    virtual void acquireArmorActor();                                                // 0x8a8
    virtual u32 getArmorDyeColorMaybe(s32 slot);                                     // 0x8b0
    virtual s32 getNumEquippedDyeableArmors();                                       // 0x8b8
    virtual bool isAnyArmorSlotEmpty();                                              // 0x8c0
    virtual bool isEquippedDyedArmor();                                              // 0x8c8
    virtual void getArmorSeriesType(sead::SafeStringBase<char>* out);                // 0x8d0
    virtual void getEnemyTeamMaybe(sead::SafeStringBase<char>* out);                 // 0x8d8
    virtual bool isFullArmorSeriesSet();                                             // 0x8e0
    virtual bool isArmorSeriesInSlotMaybe(u32 slot, void* series_type);              // 0x8e8
    virtual void getMaskType(sead::SafeStringBase<char>* out);                       // 0x8f0
    virtual bool isUnequipping();                                                    // 0x8f8
    virtual s32 getRiddenHorseGear();                                                // 0x900
    virtual s32 getRiddenMountEffectiveGear();                                       // 0x908
    virtual bool isRiddenMountAccelerating();                                        // 0x910
    virtual s32 getRiddenAnimalType();                                               // 0x918
    virtual bool isDismountRequested();                                              // 0x920
    virtual bool canTalkToNpcWhileRiding();                                          // 0x928
    virtual bool canMountAnimalMaybe();                                              // 0x930
    virtual bool isAnimHoldActive();                                                 // 0x938
    virtual s32 getAnimHoldState();                                                  // 0x940
    virtual s32 getAttackComboCount();                                               // 0x948
    virtual s32 mapWeaponSlotIndexMaybe(s32 index);                                  // 0x950
    virtual bool isGuardianTargetingPlayerMaybe();                                   // 0x958
    virtual f32 getMovementRateMaybe();                                              // 0x960
    virtual f32 getArrowChargeRate();                                                // 0x968
    virtual bool isInBowShootState();                                                // 0x970
    virtual bool isSensorAttackActiveMaybe();                                        // 0x978
    virtual bool isMasterSwordAtFullLife();                                          // 0x980
    virtual f32 getMasterSwordLifeClamped();                                         // 0x988
    virtual bool isStaminaExhausted();                                               // 0x990
    virtual void setPlayerStateToUnequipAndWait();                                   // 0x998
    virtual void setModelOpacityDirtyMaybe();                                        // 0x9a0
    virtual void setModelOpacityWithEquipment();                                     // 0x9a8
    virtual void approachModelOpacity();                                             // 0x9b0
    virtual void setActorFlag2_20WithEquipment();                                    // 0x9b8
    virtual u32 getModelBoneIndex(s32 index);                                        // 0x9c0
    virtual void doNothingMaybe();                                                   // 0x9c8
    virtual sead::Color4f& getDamageColor();                                         // 0x9d0
    virtual f32 getModelOpacityForEquipmentMaybe();                                  // 0x9d8
    virtual f32 getWarpEffectValue();                                                // 0x9e0
    virtual f32 getChemicalIceRatio();                                               // 0x9e8
    virtual void getBoneAttachedObjectMaybe();                                       // 0x9f0
    virtual f32 getNoiseRate();                                                      // 0x9f8
    virtual f32 getStatusEffectSpeed();                                              // 0xa00
    virtual s32 getExtraLife();                                                      // 0xa08
    virtual s32 getExtraEnergy();                                                    // 0xa10
    virtual void clearStatusEffects();                                               // 0xa18
    virtual void setExtraLife(s32 extra_life);                                       // 0xa20
    virtual void setExtraEnergy(f32 extra_energy);                                   // 0xa28
    virtual f32 getResistHotVal();                                                   // 0xa30
    virtual f32 getResistColdVal();                                                  // 0xa38
    virtual bool isFireHeroActive();                                                 // 0xa40
    virtual bool isRevivalFairyActive();                                             // 0xa48
    virtual bool isZoraHeroActive();                                                 // 0xa50
    virtual bool canUseRevaliGale();                                                 // 0xa58
    virtual bool canUseDarukProtection();                                            // 0xa60
    virtual bool canUseUrbosaFury();                                                 // 0xa68
    virtual bool canUseMiphaGrace();                                                 // 0xa70
    virtual f32 getWindSupportTime();                                                // 0xa78
    virtual f32 getFireSupportTime();                                                // 0xa80
    virtual f32 getElectricSupportTime();                                            // 0xa88
    virtual f32 getWaterSupportTime();                                               // 0xa90
    virtual f32 getWindSupportTimerRate();                                           // 0xa98
    virtual f32 getFireSupportTimerRate();                                           // 0xaa0
    virtual f32 getElectricSupportTimerRate();                                       // 0xaa8
    virtual f32 getWaterSupportTimerRate();                                          // 0xab0
    /// Number of uses left of the wind (Revali's Gale) champion ability.
    virtual s32 getWindSupportUseNum();  // 0xab8
    /// Number of uses left of the fire (Daruk's Protection) champion ability.
    virtual s32 getFireSupportUseNum();  // 0xac0
    /// Number of uses left of the electric (Urbosa's Fury) champion ability.
    virtual s32 getElectricSupportUseNum();   // 0xac8
    virtual void updateSupportTimerRates();   // 0xad0
    virtual bool isDarukProtectionEnabled();  // 0xad8
    /// Returns whether the super jump charge reached its ready state.
    virtual bool isSuperJumpChargeReady();                 // 0xae0
    virtual sead::Vector3f& getPlayerPosForPostCalc();     // 0xae8
    virtual f32 getNoDeathDamage();                        // 0xaf0
    virtual ksys::act::BaseProcLink& getSpAttackTarget();  // 0xaf8
    /// Returns the position of the current special attack target.
    virtual bool getSpAttackTargetPos(sead::Vector3f* out);  // 0xb00
    /// Returns whether a chemical value of the player is positive.
    virtual bool hasPositiveChemicalValue();                              // 0xb08
    virtual f32 getAtkMultiplier();                                       // 0xb10
    virtual void acquireAccessor(ksys::act::BaseProcAccessor* accessor);  // 0xb18
    virtual ksys::act::BaseProc* getBaseProcChecked();                    // 0xb20
    virtual sead::Vector3f& getPosCopy();                                 // 0xb28
    /// Returns the controller base of the controller the player uses, or null.
    virtual sead::ControllerBase* getControllerBaseMaybe();  // 0xb30

    // Champion ability queries and support timers. Only isFireHeroActive was declared so far,
    // which made every later Player virtual land on a wrong slot.
    virtual bool isRevivalFairyActive(ksys::act::ActorLinkConstDataAccess* out);  // 0xa48
    virtual bool isZoraHeroActive(ksys::act::ActorLinkConstDataAccess* out);      // 0xa50
    virtual bool canUseRevaliGale();                                              // 0xa58
    virtual bool canUseDarukProtection();                                         // 0xa60
    virtual bool canUseUrbosaFury();                                              // 0xa68
    virtual bool canUseMiphaGrace();                                              // 0xa70
    virtual f32 getWindSupportTime();                                             // 0xa78
    virtual f32 getFireSupportTime();                                             // 0xa80
    virtual f32 getElectricSupportTime();                                         // 0xa88
    virtual f32 getWaterSupportTime();                                            // 0xa90
    virtual f32 getWindSupportTimerRate();                                        // 0xa98
    virtual f32 getFireSupportTimerRate();                                        // 0xaa0
    virtual f32 getElectricSupportTimerRate();                                    // 0xaa8
    virtual f32 getWaterSupportTimerRate();                                       // 0xab0
    /// Remaining uses of the wind support ability.
    virtual s32 getWindSupportUseNum();  // 0xab8
    /// Remaining uses of the fire support ability.
    virtual s32 getFireSupportUseNum();  // 0xac0
    /// Remaining uses of the electric support ability.
    virtual s32 getElectricSupportUseNum();   // 0xac8
    virtual void updateSupportTimerRates();   // 0xad0
    virtual bool isDarukProtectionEnabled();  // 0xad8
    /// @return whether the super jump charge has completed.
    virtual bool isSuperJumpChargedMaybe();             // 0xae0
    virtual sead::Vector3f& getPlayerPosForPostCalc();  // 0xae8
    virtual f32 getNoDeathDamage();                     // 0xaf0
    virtual sead::Vector3f& getSpAttackTarget();        // 0xaf8
    /// Writes the tracked attention position when it is valid.
    virtual bool getAttentionTargetPosMaybe(sead::Vector3f* out);  // 0xb00
    /// @return whether the player's chemical effect is currently active.
    virtual bool isChemicalActiveMaybe();  // 0xb08
    virtual f32 getAtkMultiplier();        // 0xb10
    /// Acquires this actor through @a accessor.
    virtual void acquireAccessor(ksys::act::BaseProcAccessor* accessor);  // 0xb18
    virtual bool getBaseProcChecked();                                    // 0xb20
    /// Returns the position the player last used for a waterfall climb.
    virtual sead::Vector3f& getPosCopy();  // 0xb28
    /// Returns the controller's action sub-object, or null if there is no controller.
    virtual void* getControllerSubObjectMaybe();  // 0xb30
    virtual bool returnsFalseMaybe();             // 0xb38
    /// Distance to the end of the waterfall at which the climb ends.
    virtual f32 getWaterFallEndDistance();  // 0xb40
    virtual bool hasFairy();                // 0xb48

    /// Returns the player position used as the origin for the Magnesis rune.
    static const sead::Vector3f&
    getPosCopyMagnesis(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns the player aim direction used by the Magnesis rune; the zero vector if there is no
    /// player.
    static const sead::Vector3f&
    getPosCopyMagnesis2(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player referenced by @a accessor has fallen out of the world.
    static bool hasFallenOutOfWorld(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the Magnesis rune may be used by this player.
    bool runeMgrCheckCanUseMagnesis();
    /// Returns whether the round remote bomb may be used by this player.
    bool runeMgrCheckCanUseRoundBomb();
    /// Returns whether the square remote bomb may be used by this player.
    bool runeMgrCheckCanUseSquareBomb();
    /// Returns whether the Cryonis rune may be used by this player.
    bool runeMgrCheckCanUseCryonis();
    /// Returns whether the camera rune may be used by this player.
    bool runeMgrCheckCanUseCamera();
    /// Returns whether the camera rune is currently selected.
    bool runeMgrCheckIsCameraSelected() const;
    /// Returns whether changing equipment is currently blocked.
    bool isEquipChangeBlocked();
    /// Returns whether the player is in a state that blocks the item commands.
    bool isInHoldBlockingState();
    /// Returns whether the player is riding a mount such as a horse or the Master Cycle.
    bool isRiding();
    /// Returns whether the player is outside the world's usable area.
    bool isOutOfWorldMaybe();

    /// Returns the position stored in the motorcycle the player is riding and whether it is set.
    bool getRiddenMotorcycleVec1178AndFlagViaIPlayer(sead::Vector3f* out);
    sead::Vector3f& getPlayerPosForPostCalcViaIPlayer();
    /// Returns the ice ratio of the player's chemical.
    f32 getChemicalIceRatioViaIPlayer();

    // The implementations of the PlayerLink (IPlayer) interface declared in actPlayerLink.h. In
    // the original these are members of the IPlayer sub-object embedded at +0xc38; they are
    // modelled as PlayerBase members here.
    sead::ControllerBase* getControllerBaseMaybeViaIPlayer();
    void onEventStartViaIPlayer();
    void onEventEndViaIPlayer();
    void onEventCancelViaIPlayer();
    void getSwordNameOrDefaultViaIPlayer(sead::BufferedSafeString* out);
    void getShieldNameOrDefaultViaIPlayer(sead::BufferedSafeString* out);
    void getBowNameOrDefaultViaIPlayer(sead::BufferedSafeString* out);
    void getArmorNameOrDefaultViaIPlayer(s32 slot, sead::BufferedSafeString* out);
    ksys::act::Actor* getEquippedSwordViaIPlayer() const;
    ksys::act::Actor* getEquippedShieldViaIPlayer() const;
    ksys::act::Actor* getEquippedBowViaIPlayer() const;
    ksys::act::Actor* getArmorActorViaIPlayer() const;
    PlayerRagdollPhysics* getRagdollPhysicsViaIPlayer() const;
    const PlayerRagdollPhysics* getRagdollPhysicsConstMaybeViaIPlayer() const;
    ksys::act::Actor* getHorseActorViaIPlayer() const;
    s32 getEquippedArrowCountViaIPlayer() const;
    bool isRidingHorseMaybeViaIPlayer() const;
    bool isDashingViaIPlayer() const;
    bool isAirborneAction() const;
    bool isSubjectiveViewViaIPlayer() const;
    bool isSquattingViaIPlayer() const;
    bool isChargingBowViaIPlayer() const;
    bool isBowEquipmentTypeViaIPlayer();
    bool isSwimmingViaIPlayer() const;
    bool isParagliderOutViaIPlayer() const;
    bool isKokkoGlide() const;
    bool isCarrying() const;
    bool isOnLadderViaIPlayer() const;
    bool isCutShieldRideViaIPlayer() const;
    bool isClimbingWaterFall() const;
    f32 getWaterFallClimbHeightViaIPlayerMaybe() const;
    void updateArmorEffectsViaIPlayer();
    bool isRidingWeaponOrItemActionMaybeViaIPlayer() const;
    f32 getDeltaFrameViaIPlayer() const;
    bool isJumpButtonTrigViaIPlayer() const;
    bool isJumpButtonHoldViaIPlayer() const;
    bool isDismountRequestedViaIPlayer() const;
    bool isInAirAfterLeavingMountViaIPlayerMaybe() const;
    bool isInDeadState() const;
    bool isGuardianTargetingPlayerViaIPlayerMaybe() const;
    bool isIndoorViaIPlayer() const;
    bool isInIndoorPaletteAreaViaIPlayer() const;
    bool isInNoMotorcycleIndoorAreaViaIPlayer() const;
    void setExtraDamageViaIPlayer(s32 damage);
    void decreaseStaminaPerSecondViaIPlayer();
    void decreaseStaminaForActionViaIPlayer();
    void resetEnergyAutoRecoverInvalidTimeViaIPlayer();
    bool isStaminaExhaustedViaIPlayer() const;
    bool isLifeZeroViaIPlayer() const;
    bool stillAliveViaIPlayer() const;
    bool isDyingOrRespawningViaIPlayer() const;
    bool isRespawnFadedOutViaIPlayerMaybe() const;
    bool canReviveWithFairyViaIPlayer() const;
    bool isHanging() const;
    bool isClimbingViaIPlayer() const;
    f32 getClimbJumpEnergyRateViaIPlayer() const;
    void requestDisableHeadLookAtViaIPlayer();
    void showRainSlipperyWallTipViaIPlayer();
    void showCannotGoAnyFartherViaIPlayer();
    void showCannotGoAnyFarther2ViaIPlayer();
    bool shouldReleaseClimbMaybeViaIPlayer() const;
    bool isInFireContact() const;
    bool isEnergyBelowTiredValueViaIPlayer() const;
    bool isRestartPosUpdatedThisFrameViaIPlayer() const;
    ksys::act::Actor* getActorDirect();
    f32 getQuietnessEffectValueViaIPlayer() const;
    sead::Color4f& getDamageColorViaIPlayer();
    /// Keeps Actor's non-const getModelOpacity() visible next to the const PlayerLink overload.
    using ksys::act::Actor::getModelOpacity;
    f32 getModelOpacity() const;
    f32 getWarpEffectValueViaIPlayer() const;
    bool isInUpdraft() const;
    void setPlayerStateToUnequipAndWaitViaIPlayer();
    s32 getCharacterFormIdxViaIPlayer() const;
    s32 getCrouchingCharacterFormIdxViaIPlayer() const;
    /// Disables (or re-enables) the player's awareness source.
    void setAwarenessSourceDisabled(bool disabled);
    /// Stores the position of a rigid body that exceeded its maximum position.
    void onMaxPositionExceeded(ksys::phys::RigidBody* body);

    /// Requests that the player's model alpha be set to @a alpha for @a duration seconds. A
    /// negative @a duration selects the duration from how the alpha compares to the current
    /// model opacity.
    static void requestAlphaMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, f32 alpha,
                                  f32 duration);
    /// Returns the PlayerBase referenced by @a accessor, or null if it does not reference one.
    static PlayerBase* getPlayerBaseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player referenced by @a accessor is indoors.
    /// The body (0x710084ee64) has not been decompiled yet; only its signature is known.
    static bool isIndoorsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Links @a enemy to the player referenced by @a accessor as its linked enemy.
    static void setLinkedEnemyMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                    ksys::act::BaseProc* enemy);
    /// Returns whether the player is using a rune. The original implementation always returns
    /// false.
    bool isUsingRuneMaybe();

    /// Returns whether the ragdoll physics flags mark the player as ragdolling. Used by the death
    /// and drowning actions to tell whether the ragdoll has already taken over the player.
    /// The body (0x710084bce8) has not been decompiled yet; only its signature is known.
    bool isRagdollActiveMaybe();

    /// Applies the pending stamina delta to the player's maximum stamina.
    void addPendingStaminaDeltaMaxStamina();

    u8 _83c[0x4];  // 0x83c

    /// Guards mRequestAlignToRiderAttachBone.
    sead::CriticalSection mRiderAlignLock;  // 0x840
    /// Set to request that the player be aligned to the rider attachment bone.
    bool mRequestAlignToRiderAttachBone;  // 0x880

    u8 _881[0xc38 - 0x881];  // 0x881

    // The PlayerLink interface that the player actor implements.
    ksys::act::PlayerLink mPlayerLink;  // 0xc38
    /// Player flag word; bit 3 is cleared while the shield is being drawn.
    u32 mPlayerFlags0;  // 0xc40
    u32 mPlayerFlags;   // 0xc44

    // Bit 0x01000000 is cleared while the player is climbing a waterfall. Bits 0x1000 and 0x2000
    // are set by switchToAnimSequenceMaybe and playUpperBodyAS; updateAS consumes them to restart
    // the animation on slot 1.
    u32 mPlayerFlags2;  // 0xc48
    /// Additional player state flags. Bit 2 is set by the actions that land the player after a
    /// side step or a back jump.
    u32 mPlayerFlags7;  // 0xc4c

    /// Player action flags. Bit 4 is set while the back-jump action is active, bits 6 and 7
    /// hold the bow charge state, and bit 10 is checked by the "Lifted" AI to decide that a
    /// carried actor has to be detached and deleted. The remaining bits are not documented yet.
    sead::BitFlag64 mPlayerFlags6;  // 0xc50

    // Guards mFlags while equipment actors are being (re)created.
    sead::CriticalSection mEquipChangeLock;  // 0xc58

    // bit 0x20 is set once the equipment change request was handed off to the game.
    u32 mFlags;  // 0xc98

    u8 _c9c[0x4];  // 0xc9c

    /// Guards mStateFlags2 while the various player systems update it.
    sead::CriticalSection mStateLock;  // 0xca0
    /// Secondary player state flags, protected by mStateLock.
    u32 mStateFlags2;  // 0xce0

    u8 _ce4[0x4];  // 0xce4
    /// State field cleared when the player starts operating the beetle; its exact meaning is
    /// unknown.
    u32 mBeetleState;  // 0xce8

    // Bit flags describing the player's current state. Bit 0 is set while a Stain action is
    // active; other bits mark squatting, being in the air, climbing, hanging on a wall, ...
    u32 mStateFlags;  // 0xcec

    union {
        /// Additional player state flags. Bit 23 is set while the player is on the wake board.
        u32 mPlayerFlags3;  // 0xcf0
        struct {
            /// Low byte of mPlayerFlags3; bit 3 is set while the player is in the air after
            /// leaving a mount.
            u8 mPlayerFlags3Low;  // 0xcf0
            /// Second byte of mPlayerFlags3; bit 6 is set while the player is climbing a
            /// waterfall.
            u8 mPlayerFlags3High;  // 0xcf1
            union {
                /// The two player state flag bytes below, read as a halfword by the camera
                /// rune check.
                u16 mPlayerStateFlags16;  // 0xcf2
                struct {
                    /// Player state flags. Bit 6 is set while the Magnesis rune is holding an
                    /// object.
                    u8 mPlayerStateFlags;  // 0xcf2
                    /// More player state flags; bit 1 blocks the runes and bit 6 blocks the
                    /// item/bomb equip animations.
                    u8 mPlayerStateFlags2;  // 0xcf3
                };
            };
        };
    };

    /// Additional player state flags. Bit 1 is set while the player is clinging to a wall, which
    /// suspends controller-driven movement and blocks holding, runes, the camera and event ground
    /// checks. Bit 0x200000 is set while the step move action is active.
    u32 mPlayerFlags4;  // 0xcf4

    /// Additional player state flags. Bit 2 blocks the item commands for weapons and also stops
    /// the menu from being opened.
    u32 mPlayerFlags5;  // 0xcf8

    /// Bit 0 is set while the player is in the air.
    u8 mIsInAir;  // 0xcfc

    u8 _cfd[0x13];  // 0xcfd

    /// Set every frame while the attention system holds a target in the enemy priority slot.
    bool mHasEnemyAttentionTarget;  // 0xd10
    /// Set while the player is carrying an actor (attached as the connected calc child).
    bool mIsCarryingActor;  // 0xd11

    /// Set while the round remote bomb has been dropped.
    bool mIsRemoteBombRoundActive;  // 0xd12
    /// Set while the square remote bomb has been dropped.
    bool mIsRemoteBombSquareActive;  // 0xd13

    u8 _d14[0x4];  // 0xd14

    /// The player's current hell (trial) type; -1 when unset.
    s32 mHellType;  // 0xd18

    /// Quadrant classification of an angle index (0..3); the player's turning actions store the
    /// result here and pick their animation variant from it.
    u8 mAngleIdxQuadrant;  // 0xd1c

    u8 _d1d[0xd24 - 0xd1d];  // 0xd1d

    /// Cut type of the equipped weapon; -1 while no weapon is equipped. getAttackCutType() maps
    /// this to the cut behaviour used when attacking grass and similar objects.
    s32 mEquippedWeaponCutTypeMaybe;  // 0xd24

    u8 _d28[0xd30 - 0xd28];  // 0xd28

    /// Equipment type name that the equipment type queries (isBowEquipmentType, ...) compare
    /// against the names returned by getEquipmentTypeName().
    sead::FixedSafeString<32> mEquipmentTypeName;  // 0xd30

    /// The equipment type name of the item the player is currently holding, e.g. "None" or
    /// "ShiekahStone". The rune checks compare it against getEquipmentTypeName() values.
    sead::FixedSafeString<32> mHeldItemTypeName;  // 0xd68

    // Name of the actor that last dealt damage to the player.
    sead::SafeString mLastDamageAttackerName;  // 0xda0

    u8 _db0[0xe58 - 0xdb0];  // 0xdb0

    /// Target height the player climbs to while swimming up a waterfall.
    f32 mWaterFallTargetY;  // 0xe58

    u8 _e5c[0xe60 - 0xe5c];  // 0xe5c
    /// Colour applied to the player's model when the player is damaged.
    sead::Color4f mDamageColor;  // 0xe60

    /// Pending life deltas, accumulated per CPU core and applied on the next life update.
    sead::SafeArray<s32, 3> mPendingLifeDelta;  // 0xe70
    /// Pending stamina deltas, accumulated per CPU core and applied on the next stamina update.
    sead::SafeArray<f32, 3> mPendingStaminaDelta;  // 0xe7c

    u8 _e88[0xe98 - 0xe88];  // 0xe88

    /// Link to the sand seal the player rides while wakeboarding.
    ksys::act::BaseProcLink mSandSealLink;  // 0xe98

    u8 _ea8[0xeb8 - 0xea8];  // 0xea8

    // Guards the pending equipment change requests below.
    sead::CriticalSection mPendingEquipChangeLock;  // 0xeb8

    /// The equipment change requests queued up by switchEquipment() and applied a few frames
    /// later.
    struct PendingEquipChange {
        PendingEquipChange();

        // Equipment actor names that are queued up to be equipped, indexed by
        // CreateEquipmentSlot.
        sead::FixedSafeString<64> names[6];  // 0x0

        // Number of frames (or delay) to wait before each queued change is applied.
        s32 frames[6] = {0, 0, 0, -1, -1, -1};  // 0x210

        // Set when a weapon (sword/shield/bow) change request is pending; indexed by the weapon
        // slots.
        bool weaponChangeFlags[3] = {};  // 0x228
        u8 _22b;                         // 0x22b

        // Extra value carried by a pending weapon change request. The original stores these
        // unaligned.
        u64 weaponChangeValueSword __attribute__((packed)) = 0;   // 0x22c
        u64 weaponChangeValueShield __attribute__((packed)) = 0;  // 0x234
        u64 weaponChangeValueBow __attribute__((packed)) = 0;     // 0x23c
    };
    KSYS_CHECK_SIZE_NX150(PendingEquipChange, 0x248);
    PendingEquipChange mPendingEquipChange;  // 0xef8

    /// Guards the pending item status effect values below.
    sead::CriticalSection mItemStatusEffectLock;  // 0x1140

    // Pending item status effect values. Each pair is a rate/value and the time it lasts for.
    f32 mItemVelRate;                 // 0x1180
    f32 mItemVelTime;                 // 0x1184
    f32 mItemSwimVelRate;             // 0x1188
    f32 mItemSwimVelTime;             // 0x118c
    f32 mItemClimbVelRate;            // 0x1190
    f32 mItemClimbVelTime;            // 0x1194
    s32 mExtraLife;                   // 0x1198
    f32 mExtraLifeTime;               // 0x119c
    f32 mExtraEnergy;                 // 0x11a0
    f32 mExtraEnergyTime;             // 0x11a4
    s32 mItemAttackRate;              // 0x11a8
    f32 mItemAttackTime;              // 0x11ac
    s32 mItemDefenceRate;             // 0x11b0
    f32 mItemDefenceTime;             // 0x11b4
    s32 mItemHotLevelAdd;             // 0x11b8
    f32 mItemHotLevelAddTime;         // 0x11bc
    s32 mItemColdResistLevelAdd;      // 0x11c0
    f32 mItemColdResistLevelAddTime;  // 0x11c4
    s32 mItemBurnLevelAdd;            // 0x11c8
    f32 mItemBurnLevelAddTime;        // 0x11cc
    s32 mItemFreezeLevelAdd;          // 0x11d0
    f32 mItemFreezeLevelAddTime;      // 0x11d4
    s32 mItemElectricLevelAdd;        // 0x11d8
    f32 mItemElectricLevelAddTime;    // 0x11dc
    s32 mItemLightningLevelAdd;       // 0x11e0
    f32 mItemLightningLevelAddTime;   // 0x11e4
    s32 mItemNoiseRate;               // 0x11e8
    f32 mItemNoiseTime;               // 0x11ec

    u8 _11f0[0x1238 - 0x11f0];  // 0x11f0

    /// Guards the slow time requester state below.
    sead::CriticalSection mSlowTimeRequesterLock;  // 0x1238
    /// Whether the just-avoid action requested slow motion.
    bool mSlowTimeRequested;  // 0x1278

    /// Link of the actor that the player's side-step and just-avoid actions hand to the
    /// attention system so that it points at the actor they are reacting to; also the slow time
    /// requester link returned by getSlowTimeRequesterLink().
    ksys::act::BaseProcLink mAttentionTargetLink;  // 0x1280

    /// Name of the animation the flurry rush requested by the just-avoid action should use.
    sead::FixedSafeString<32> mSlowTimeRequesterName;  // 0x1290

    u8 _12c8[0x1358 - 0x12c8];  // 0x12c8

    /// Guards mParashawlStartReserved.
    sead::CriticalSection mParashawlStartLock;  // 0x1358
    /// Set while the player has reserved a paraglider start.
    bool mParashawlStartReserved;  // 0x1398

    u8 _1399[0x1478 - 0x1399];  // 0x1399

    /// Guards mModelOpacityDirty.
    sead::CriticalSection mModelOpacityLock;  // 0x1478
    /// Set when the model opacity needs to be recomputed.
    bool mModelOpacityDirty;  // 0x14b8

    u8 _14b9[0x14c0 - 0x14b9];  // 0x14b9

    /// Set while a slow time requester window is active; blocks event starts.
    bool mIsSlowTimeRequesterActiveMaybe;  // 0x14c0

    u8 _14c1[0x14c4 - 0x14c1];  // 0x14c1

    /// Window during which the slow time requester is active.
    ksys::Timer mSlowTimeRequesterTimer;  // 0x14c4
    /// Cooldown of the slow time requester.
    ksys::Timer mSlowTimeRequesterCooldownTimer;  // 0x14d0

    u8 _14dc[0x1530 - 0x14dc];  // 0x14dc

    /// Guards mLinkedEnemyLink.
    sead::CriticalSection mLinkedEnemyLock;  // 0x1530
    /// Link to the enemy the player has currently linked (e.g. via the Magnesis rune).
    ksys::act::BaseProcLink mLinkedEnemyLink;  // 0x1570

    u8 _1580[0x1610 - 0x1580];  // 0x1580

    /// Guards mWarpEffectValueDirty and mWarpEffectValue.
    sead::CriticalSection mWarpEffectValueLock;  // 0x1610
    /// Set when a new warp effect value was requested.
    bool mWarpEffectValueDirty;  // 0x1650
    /// Warp effect value requested by the warp rune.
    f32 mWarpEffectValue;  // 0x1654

    /// Guards the restart buffer below.
    sead::CriticalSection mRestartBufLock;  // 0x1658
    /// Set once a restart position and angle have been stored.
    bool mRestartBufSet;  // 0x1698
    /// Position stored by setRestartBuf; used when the player is restarted.
    sead::Vector3f mRestartBufPos;  // 0x169c
    /// Y angle stored by setRestartBuf; used when the player is restarted.
    f32 mRestartBufAngle;  // 0x16a8

    /// Guards the model alpha request fields below.
    sead::CriticalSection mAlphaRequestLock;  // 0x16b0
    /// Set when a new alpha request is pending.
    bool mAlphaRequestDirty;  // 0x16f0
    /// Alpha requested for the player's model.
    f32 mRequestedAlpha;  // 0x16f4
    /// How long the requested alpha should take to apply.
    f32 mRequestedAlphaDuration;  // 0x16f8

    u8 _16fc[0x1700 - 0x16fc];  // 0x16fc

    /// Guards mNewPlayerMtx.
    sead::CriticalSection mNewPlayerMtxLock;  // 0x1700
    /// Matrix the player is placed at on the next frame (used for warps).
    sead::Matrix34f mNewPlayerMtx;  // 0x1740

    /// Position the player last used for a waterfall climb.
    sead::Vector3f mWaterFallBasePos;  // 0x1770

    u8 _177c[0x17d0 - 0x177c];  // 0x177c

    /// The controller the player is currently using.
    uking::ReplayableController* mController;  // 0x17d0

    u8 _17d8[0x17f0 - 0x17d8];  // 0x17d8

    /// Per-action latch flag. PlayerIceGrabReady sets it when it detached the actor the player
    /// was carrying and clears it on the following frame; PlayerWakeBoardReady uses it to keep
    /// track of whether the sand seal actor is ready.
    bool mIsChildActorReady;  // 0x17f0
    /// Set once the wake board physics has been started.
    bool mIsWakeBoardStarted;  // 0x17f1

    u8 _17f2[0x1800 - 0x17f2];  // 0x17f2

    // Per-action scratch value: actions that temporarily speed up their movement or raise a
    // physics limit stash the value they need later in this slot. WaterDivingJump keeps the
    // character controller's impulse limit here so that leave_ can restore it, DiveMove stores
    // the scale its animation-driven speed is multiplied by.
    union {
        /// Maximum impulse saved by actions that temporarily raise the character controller's
        /// limit.
        f32 mSavedMaxImpulse;  // 0x1800
        /// Scale factor the player's actions apply to the animation-driven movement speed, e.g.
        /// the distance a dive move still has to cover divided by the distance its animation
        /// drives.
        f32 mAnimSpeedScale;  // 0x1800
    };
    u8 _1804[0x1810 - 0x1804];  // 0x1804

    /// Position the player has to stay close to while charging the super jump. The charge action
    /// copies mWaterFallBasePos here on enter and cancels the charge once the two drift apart.
    sead::Vector3f mSuperJumpChargeStartPos;  // 0x1810

    u8 _181c[0x1834 - 0x181c];  // 0x181c

    /// Yaw index the player's actions add to the facing yaw index when they set @ref mFacingYawIdx.
    u32 mFacingYawOffset;       // 0x1834
    u8 _1838[0x1844 - 0x1838];  // 0x1838
    /// Countdown timer used by the player's actions, started from their static time parameters.
    ksys::Timer mActionTimer;  // 0x1844
    /// Timer that measures how long the player has been pulling the Master Sword. It advances
    /// one frame per frame and is rebased by the pull action every time the interval has elapsed.
    ksys::Timer mSwordPullTimer;  // 0x1850
    u8 _185c[0x1868 - 0x185c];    // 0x185c

    s32 mMaxLife;     // 0x1868
    f32 mMaxStamina;  // 0x186c
};

u32 getDeathReason(PlayerBase* player);

/// Enables the contact layers that let the player stand on the ground.
void enablePlayerGroundCollisions(ksys::act::Actor* actor);

/// Disables the contact layers that let the player stand on the ground.
void disablePlayerGroundCollisions(ksys::act::Actor* actor);

/// Returns whether the actor acquired by @a accessor is in the given element state.
bool checkActorElementState(const ksys::act::ActorLinkConstDataAccess& accessor, s32 element_state);

/// Returns whether the actor acquired by @a accessor is in any of the element states in
/// @a element_states.
bool checkActorAnyElementState(const ksys::act::ActorLinkConstDataAccess& accessor,
                               s32 element_states);

/// Returns the attention action code of the actor the player's attention system currently points
/// at, or AttActionCode::None when it has no target.
ksys::act::AttActionCode getAttentionActionCode();

/// Returns whether @a actor is touching the ground.
bool isActorOnGroundContact(ksys::act::Actor* actor, bool check_ridden);

/// Returns the remote bomb parameter (the maximum distance in metres) for the remote bomb upgrade
/// level the player has unlocked. 0x710084cf9c
f32 getRemoteBombParamForUpgradeLevel(ksys::act::Actor* actor);

}  // namespace uking::act

namespace uking {

/// @return whether @a controller's action button is triggering the given action.
bool isPlayerActionButtonTrig(ReplayableController* controller, s32 action);

/// @return whether @a controller's action button is being held for the given action.
bool isPlayerActionButtonHold(ReplayableController* controller, s32 action);

}  // namespace uking
