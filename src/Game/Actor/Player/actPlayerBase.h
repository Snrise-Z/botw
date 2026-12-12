#pragma once

#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
class BaseProcAccessor;
}  // namespace ksys::act

namespace uking::act {

// TODO
class PlayerBase : public ksys::act::Actor {
public:
    // FIXME: name for x and name+type for y
    void switchEquipment(const sead::SafeString& slot, int frames, int x = -1,
                         const uintptr_t& y = {});

    /// Extra energy/life of the player referenced by the accessor (0 if there is no player).
    static s32 getExtraEnergy(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getExtraLife(const ksys::act::ActorLinkConstDataAccess& accessor);

    // FIXME: name for x
    void setExtraLife(s32 extra_life, f32 x);

    static bool isRidingSandSeal(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool getSandSealActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                 ksys::act::BaseProcAccessor* out);
    static bool isPullSwordFailingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether any of the player's armor slots is empty.
    static bool isAnyArmorSlotEmpty(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is standing on ground that the foot can cross.
    static bool isBgCrossFoot(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is standing on ground that the foot can slide across.
    static bool isBgCrossSlideFoot(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the player is sliding down a slope.
    static bool isSlopeSliding(const ksys::act::ActorLinkConstDataAccess& accessor);

    // Actor's virtuals occupy the first slots of the vtable. The remaining slots have not been
    // decompiled: the lower ones belong to CombatActor/DynamicActor and the rest to PlayerBase.
    // They are declared here (in vtable order) so that virtual calls through a PlayerBase land on
    // the same slots as in the original.
    virtual void m148();                                 // 0x4a0
    virtual void m149();                                 // 0x4a8
    virtual void m150();                                 // 0x4b0
    virtual void m151();                                 // 0x4b8
    virtual void m152();                                 // 0x4c0
    virtual void m153();                                 // 0x4c8
    virtual void m154();                                 // 0x4d0
    virtual void m155();                                 // 0x4d8
    virtual void m156();                                 // 0x4e0
    virtual void m157();                                 // 0x4e8
    virtual void m158();                                 // 0x4f0
    virtual void m159();                                 // 0x4f8
    virtual void m160();                                 // 0x500
    virtual void m161();                                 // 0x508
    virtual void m162();                                 // 0x510
    virtual void m163();                                 // 0x518
    virtual void m164();                                 // 0x520
    virtual void m165();                                 // 0x528
    virtual void m166();                                 // 0x530
    virtual void m167();                                 // 0x538
    virtual void m168();                                 // 0x540
    virtual void m169();                                 // 0x548
    virtual void m170();                                 // 0x550
    virtual void m171();                                 // 0x558
    virtual void m172();                                 // 0x560
    virtual void m173();                                 // 0x568
    virtual void m174();                                 // 0x570
    virtual void m175();                                 // 0x578
    virtual void m176();                                 // 0x580
    virtual bool isRidingHorse();                        // 0x588
    virtual void m178();                                 // 0x590
    virtual void isBowEquipmentType();                   // 0x598
    virtual void isReloadingOrChargingOrShootingBow();   // 0x5a0
    virtual void isPlayingWeaponThrowChargeOrThrowAS();  // 0x5a8
    virtual void isPlayingWeaponThrowAS();               // 0x5b0
    virtual void isPlayingHorseBowEndUpperAS();          // 0x5b8
    virtual void m184();                                 // 0x5c0
    virtual void isHangingOnWall();                      // 0x5c8
    virtual void isClimbing();                           // 0x5d0
    virtual void isOnLadder();                           // 0x5d8
    virtual void isSwimming();                           // 0x5e0
    virtual void isSwimDashActive();                     // 0x5e8
    virtual void isDiveMoveActive();                     // 0x5f0
    virtual void isWaterFallActive();                    // 0x5f8
    virtual void m192();                                 // 0x600
    virtual void isShieldRide_();                        // 0x608
    virtual void isParagliderOut();                      // 0x610
    virtual void isParagliderLanding();                  // 0x618
    virtual void isKokkoGlideActive();                   // 0x620
    virtual void m197();                                 // 0x628
    virtual void isNoShieldDamageFloor();                // 0x630
    virtual void isSquatting();                          // 0x638
    virtual void isInAir();                              // 0x640
    virtual void isCaught();                             // 0x648
    virtual void isSubjectiveView();                     // 0x650
    virtual void isGrabPouchUpperASActive();             // 0x658
    virtual void isDyingOrRespawning();                  // 0x660
    virtual void isBlownOffOrDying();                    // 0x668
    virtual void isRespawnFadedOutMaybe();               // 0x670
    virtual void isLargeDamageBlownOff();                // 0x678
    virtual void m208();                                 // 0x680
    virtual void m209();                                 // 0x688
    virtual void m210();                                 // 0x690
    virtual void m211();                                 // 0x698
    virtual void isCameraChaseBlocked();                 // 0x6a0
    virtual void isMasterSwordEquipped();                // 0x6a8
    virtual void m214();                                 // 0x6b0
    virtual void m215();                                 // 0x6b8
    virtual void armorEffectHasWakeWindEffect();         // 0x6c0
    virtual void m217();                                 // 0x6c8
    virtual void m218();                                 // 0x6d0
    virtual void m219();                                 // 0x6d8
    virtual void m220();                                 // 0x6e0
    virtual void m221();                                 // 0x6e8
    virtual void isInPlayerDeadAI();                     // 0x6f0
    virtual void getRiddenMotorcycleVec1178AndFlag();    // 0x6f8
    virtual void isDoingChargeAttack();                  // 0x700
    virtual void isPlayingWeaponEquipAS();               // 0x708
    virtual void isPlayingItemEquipOrBombReadyAS();      // 0x710
    virtual void isHoldingKatana();                      // 0x718
    virtual void releaseCarriedObject();                 // 0x720
    virtual void stopSlowTime();                         // 0x728
    virtual void m230();                                 // 0x730
    virtual void getWeaponBonusRate();                   // 0x738
    virtual void getAncientAttackRate();                 // 0x740
    virtual void getWeaponBrakeRate();                   // 0x748
    virtual void getUpperUseMantleType();                // 0x750
    virtual void getTemperature();                       // 0x758
    virtual void getBoneAttackRate();                    // 0x760
    virtual void isJumpButtonTrig();                     // 0x768
    virtual void isJumpButtonHold();                     // 0x770
    virtual void m239();                                 // 0x778
    virtual void m240();                                 // 0x780
    virtual void m241();                                 // 0x788
    virtual void m242();                                 // 0x790
    virtual void isReloadingOrChargingBow();             // 0x798
    virtual void getAimDir();                            // 0x7a0
    virtual void getPosCopyMagnesis3Maybe();             // 0x7a8
    virtual void getAimBasePos();                        // 0x7b0
    virtual void m247();                                 // 0x7b8
    virtual void getEquippedBowLength();                 // 0x7c0
    virtual void m249();                                 // 0x7c8
    virtual void m250();                                 // 0x7d0
    virtual void m251();                                 // 0x7d8
    virtual void m252();                                 // 0x7e0
    virtual void m253();                                 // 0x7e8
    virtual void m254();                                 // 0x7f0
    virtual void m255();                                 // 0x7f8
    virtual void isItemOrBombStartASPlaying();           // 0x800
    virtual void isItemStartASPlaying();                 // 0x808
    virtual void getClimbMoveAngle();                    // 0x810
    virtual void m259();                                 // 0x818
    virtual void m260();                                 // 0x820
    virtual void getLadderMoveAngle();                   // 0x828
    virtual void isGroundForEvent();                     // 0x830
    virtual void getRagdollPhysics();                    // 0x838
    virtual void getRagdollPhysicsConst();               // 0x840
    virtual void m265();                                 // 0x848
    virtual void switchEquipmentForEvent();              // 0x850
    virtual void equipWeapon();                          // 0x858
    virtual bool isWeaponEquipped();                     // 0x860
    virtual bool isShieldEquipped();                     // 0x868
    virtual bool isBowEquipped();                        // 0x870

    // These player fields have not been decompiled yet.
    u8 _840[0x408];  // 0x840

    u32 mPlayerFlags;  // 0xc44

    u8 _c48[0x10];  // 0xc48

    // Guards mFlags while equipment actors are being (re)created.
    sead::CriticalSection mEquipChangeLock;  // 0xc58

    // bit 0x20 is set once the equipment change request was handed off to the game.
    u32 mFlags;  // 0xc98

    u8 _c9c[0x7c];  // 0xc9c

    /// The player's current hell (trial) type; -1 when unset.
    s32 mHellType;  // 0xd18

    u8 _d1c[0x84];  // 0xd1c

    // Name of the actor that last dealt damage to the player.
    sead::SafeString mLastDamageAttackerName;  // 0xda0

    u8 _db0[0x108];  // 0xdb0

    // Guards the pending equipment change requests below.
    sead::CriticalSection mPendingEquipChangeLock;  // 0xeb8

    // Equipment actor names that are queued up to be equipped, indexed by CreateEquipmentSlot.
    sead::FixedSafeString<64> mPendingEquipChangeNames[6];  // 0xef8

    // Number of frames (or delay) to wait before each queued change is applied.
    s32 mPendingEquipChangeFrames[6];  // 0x1108

    // Set when a weapon (sword/shield/bow) change request is pending; indexed by the weapon slots.
    bool mPendingWeaponChangeFlags[3];  // 0x1120
    u8 _1123;                           // 0x1123

    // Extra value carried by a pending weapon change request. The original stores these unaligned.
    u64 mPendingWeaponChangeValueSword __attribute__((packed));   // 0x1124
    u64 mPendingWeaponChangeValueShield __attribute__((packed));  // 0x112c
    u64 mPendingWeaponChangeValueBow __attribute__((packed));     // 0x1134
};

/// Returns whether the actor acquired by @a accessor is in the given element state.
bool checkActorElementState(const ksys::act::ActorLinkConstDataAccess& accessor, s32 element_state);

}  // namespace uking::act
