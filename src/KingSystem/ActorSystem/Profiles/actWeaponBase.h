#pragma once

#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace ksys {
namespace eco {
enum class WeaponModifier;
}
}  // namespace ksys

namespace ksys::act {

class BaseProcHandle;
class InstParamPack;

/// Returns the weapon modifier to use when scaling the weapon called @a unit_config_name.
/// @param judge_type the "SharpWeaponJudgeType" of the placement object; only the value 1
///                   randomly upgrades the weapon to a blue modifier.
/// @param unit_config_name the name of the weapon actor.
eco::WeaponModifier getRandomWeaponModifier(s32 judge_type,
                                            const sead::SafeString& unit_config_name);

/// Creates the weapon actor called @a name at @a mtx.
/// @param sleep_after_init whether the actor should be put to sleep after it has been created.
/// @param no_display whether the actor should be created without a display ("@ND").
/// @param life the actor's life; -1 uses the value from the actor parameter file.
/// @param params optional extra instance parameters to add to the created actor.
/// @param scale the actor's scale ("@S").
Actor* createWeaponND(const char* name, const sead::Matrix34f& mtx, sead::Heap* heap,
                      bool sleep_after_init, bool no_display, s32 life, InstParamPack* params,
                      f32 scale);

class WeaponBase : public Actor {
    SEAD_RTTI_OVERRIDE(WeaponBase, Actor)
public:
    explicit WeaponBase(const BaseProc::CreateArg& arg);
    ~WeaponBase() override;

    void onEnterCalcInit() override;

    bool areExtraActorsReady() const;
    bool hasCanPullGiantObjectTag();

    /// Describes an action that an equipped weapon should perform on a later frame.
    /// The individual meaning of @a attack_flag0 through @a attack_flag4 is not known yet; all
    /// decompiled callers pass the same values (1, 1, 0, 1 and 0 respectively).
    struct PendingData {
        s32 action;        // 0x00
        s32 action_arg;    // 0x04
        f32 value;         // 0x08
        f32 rate;          // 0x0c
        s32 dir_type;      // 0x10
        u8 flag;           // 0x14
        s32 attack_flag0;  // 0x18
        s32 attack_flag1;  // 0x1c
        s32 attack_flag2;  // 0x20
        s32 attack_flag3;  // 0x24
        u8 attack_flag4;   // 0x28
    };

    void spawnExtraActor1();
    void spawnExtraActor2();

    static void requestCreateWeaponActor(const char* actor, const sead::Matrix34f& matrix,
                                         f32 scale, sead::Heap* heap,
                                         ksys::act::BaseProcHandle* handle, s32 life,
                                         ksys::act::InstParamPack* params, s32 task_lane_id);

    bool isHeldByEnemy() override;
    virtual Actor* getParentActor();
    virtual bool hasParentActor_();
    virtual bool hasParentActor();
    virtual bool isParentEqualToById(BaseProc* proc);
    virtual bool isParentEqual(const BaseProcLink& link);
    /// @return whether the weapon is currently being held.
    virtual bool isHeld();
    virtual bool isParentActorValidMaybe();
    virtual bool isParentPlayerGrabHoldMaybe();
    virtual bool isParentPlayerSquatting();
    /// @return whether the weapon is held by the player (i.e. its parent is a player actor).
    virtual bool isParentPlayer();
    /// @return whether the weapon is held by an NPC.
    virtual bool isParentNpc();
    /// @return the name of the actor spawned by spawnExtraActor1().
    virtual const sead::SafeString& getSpawnedActorName1() const;
    /// @return the name of the actor spawned by spawnExtraActor2().
    virtual const sead::SafeString& getSpawnedActorName2() const;
    /// @return whether the extra actor link has been set.
    virtual bool hasExtraActor() const;
    virtual void getExtraActor1Maybe();
    virtual void getExtraActor2Maybe();
    virtual void getNodeNameMaybe();
    /// Returns the rotation the weapon is equipped with, relative to its parent.
    virtual void getEquipRotOffset();
    /// Returns the translation the weapon is equipped with, relative to its parent.
    virtual void getEquipTransOffset();
    /// Returns the rotation the weapon is held with, relative to its parent.
    virtual void getHoldRotOffset();
    /// Returns the translation the weapon is held with, relative to its parent.
    virtual void getHoldTransOffset();
    virtual void getParentEquipRotOffsetMaybe();
    virtual void getParentEquipTransOffsetMaybe();
    virtual void getParentHoldRotOffsetMaybe();
    virtual void getParentHoldTransOffsetMaybe();
    virtual bool equip(s32 index, BaseProc* actor, const char* node_name, const char* pod_node_name,
                       bool a, bool b);
    /// Unequips the weapon from its parent actor and clears its parent link.
    virtual bool unequip();
    /// Drops the weapon, detaching it from its parent actor and queueing it for the physical
    /// drop at @a pos.
    virtual bool drop(const sead::Vector3f* pos, bool a, bool b, void* c, bool d);
    virtual void requestDropAtPos();
    virtual void requestPorchDrop();
    virtual void requestThrowWithRawVelocity();
    virtual void clearParentMaybe();
    virtual void setParentActorMaybe();
    virtual void notifyPlayerWeaponBroken();
    virtual bool onEquippedMaybe();
    virtual bool isFlagBit3Maybe();
    virtual bool isBowChargeActive();
    virtual bool isStateEquippedMaybe();
    virtual bool isDamageCalcDelegatedToParent();
    virtual bool isDropPending();
    virtual bool isUnequipping();
    virtual bool isStateHeldMaybe();
    virtual bool isStateUnattachedMaybe();
    virtual bool isState4Maybe();
    virtual bool isDropFromHand();
    virtual bool isDropFlagMaybe();
    virtual bool isUnequippingMaybe();
    virtual bool isParentGuardianMini();
    virtual bool hasParamFlagMaybe();
    virtual bool getBindMyNodeName();
    virtual void applyEquipRequestMaybe();
    virtual bool m199_drop();
    virtual void detachFromParent();
    virtual void setNodeNameMaybe();
    virtual void setEquipFlagMaybe(bool on);
    virtual bool isEquipFlagSetMaybe();
    virtual bool isActiveEventDemo000To002();
    virtual bool shouldUpdateThrowBodyMaybe();
    virtual void onPickedUp();
    virtual void onThrown();
    virtual void onReleased();
    virtual void setThrowVelocity(sead::Vector3f& vec);
    virtual bool isAlwaysFalseMaybe();
    virtual bool isOnGround_();  // the weapon-specific ground test, distinct from Actor::isOnGround
    virtual bool isBgGroundHit();
    virtual bool isPlayerControlled();
    virtual bool hasChemicalEnergyForUse();
    virtual void setWakeUpState();
    virtual bool isShieldStowedOnPlayer();
    virtual void getParentPlayerEquipNodeName();
    virtual bool isFireGuarding();
    virtual bool isMasterSword();
    virtual void masterSwordReturnToForest();
    virtual phys::RigidBody* getThrowRigidBody();
    virtual bool hasNockedArrow();
    virtual s32 getArrowCount();
    // Keeps Actor::getScale() visible next to the out-parameter overload.
    using Actor::getScale;
    /// Writes the scale the weapon is displayed with into @a out_scale. The default is unscaled.
    virtual void getScale(sead::Vector3f& out_scale);
    virtual bool isFlagFD8Maybe();
    virtual bool getParentValueMaybe();
    virtual bool hasHoldOffsetChanged();
    virtual void onHolderDeleteRequested();
    virtual void updateLifeAndSetBrokenFlag();
    virtual bool isWeaponType0Or1Or2();
    virtual bool isSmallSword();
    virtual bool isLargeSword();
    virtual bool isSpear();
    virtual bool isShield();
    /// @return whether the weapon is a bow.
    virtual bool isBow();
    virtual bool isThrowingWeapon();
    virtual bool isThrowingBreakWeapon();
    virtual bool isParentPlayerOrPauseMenuMaybe();
    virtual bool isFlagForDeleteMaybe();
    virtual void getParentWeaponAffectRotOffsetShield();
    virtual void getParentWeaponAffectTransOffsetShield();
    virtual void getParentWeaponAffectRotOffsetBow();
    virtual void getParentWeaponAffectTransOffsetBow();
    virtual void addParentHorseRiderWeaponTransOffsetMaybe();
    virtual void getSquatPlayerHoldTransAddOffset();
    virtual void getSquatPlayerHoldRotAddOffset();
    virtual void getParentArmorAffectTransOffsetShield();
    virtual void getParentArmorAffectRotOffsetShield();
    virtual void calcPorchDropMtx(const sead::Matrix34f& mtx, Actor* actor);
    virtual bool shouldKeepChildBulletOnDelete();

protected:
    void onEnterDelete_() override;

    // Helpers that are not part of the public interface.
    void resetModelFlagsMaybe();

public:
    // Used by actions that only hold a plain Actor pointer.
    void setVelocity(sead::Vector3f& vec);
    void setAngularVelocity(sead::Vector3f& vec);

protected:
    bool drop_(const sead::Vector3f& pos, const sead::Vector3f& vel, bool param);

public:
    /* 0x840 */ sead::CriticalSection mCS;
    /* 0x880 */ BaseProcLink _880;
    /* 0x890 */ BaseProcLink _890;
    /* 0x8a0 */ sead::FixedSafeString<32> _8a0;
    /* 0x8d8 */ sead::FixedSafeString<32> _8d8;
    /// The velocity to give the weapon when it is released.
    /* 0x910 */ sead::Vector3f mDropVelocity{0, 0, 0};
    /* 0x91c */ s32 _91c = -1;
    /// Attachment state: 0 while equipped, 1 while unequipping, 2 while held,
    /// 3 once the parent link has been cleared, 0xff while not attached.
    /* 0x920 */ u8 mState = 0xff;
    /// Set while the parent actor is responsible for this weapon's damage calculation.
    /* 0x921 */ bool mDamageCalcDelegatedToParent = false;
    /// Drop request flags, filled in by the request*Drop helpers and read by m199_drop().
    /* 0x922 */ bool mDropFromHand = false;
    /// Extra drop request flag; read by isDropFlagMaybe().
    /* 0x923 */ bool mDropFlag = false;
    /* 0x924 */ bool mDropSpins = false;
    /* 0x925 */ bool mDropPending = false;
    /// The position the weapon is snapped to when dropped.
    /* 0x928 */ sead::Vector3f mDropPos{0, 0, 0};
    /* 0x934 */ bool mPorchDrop = false;
    /* 0x935 */ bool mThrowWithRawVelocity = false;
    /* 0x936 */ bool mDropAtPos = false;
    /* 0x938 */ BaseProcLink mParentLink;
    /* 0x948 */ BaseProcLink _948;
    /* 0x958 */ BaseProcLink mExtraActorLink;
    /// Node name the weapon is bound to while it is equipped (not held).
    /* 0x968 */ sead::FixedSafeString<32> mEquipNodeName;
    /// Node name the weapon is bound to while it is held.
    /* 0x9a0 */ sead::FixedSafeString<32> mHoldNodeName;
    /* 0x9d8 */ u64 _9d8 = 0;
    /* 0x9e0 */ u64 _9e0 = 0;
    /* 0x9e8 */ u64 _9e8 = 0;
    /* 0x9f0 */ s32 _9f0 = -1;
    /* 0x9f4 */ sead::BitFlag8 mFlags;
    /* 0x9f8 */ s32 _9f8 = -1;
    /* 0xa00 */ ModelBindInfo mModelBindInfo;
    /* 0xaa0 */ BaseProcHandle mExtraActorHandle;
    /* 0xab0 */ u8 _ab0 = 0;
};
KSYS_CHECK_SIZE_NX150(WeaponBase, 0xab8);

}  // namespace ksys::act
