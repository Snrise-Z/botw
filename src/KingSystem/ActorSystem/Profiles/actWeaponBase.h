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
    void preCalc() override;
    void postCalc() override;

    /// @return the equipment scale that the NpcEquipment parameter of @a npc assigns to
    ///         @a slot_index (0..3 for Scale1..Scale4), or 1.0 if it cannot be determined.
    /// The body (0x7100ef3a50) has not been decompiled yet; only its signature is known.
    f32 getNpcEquipmentScale(Actor* npc, s32 slot_index);

    /// Changes the job pause state of the weapon and optionally its extra actor (0x7100ef91b0).
    void setJobsPaused(bool paused, bool include_extra_actor);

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
    /// @return whether the weapon is currently held/carried by its parent actor.
    virtual bool isHeld();
    /// @return whether the parent actor is riding a mount.
    virtual bool isParentRidingMount();
    virtual bool isParentPlayerGrabHoldMaybe();
    virtual bool isParentPlayerSquatting();
    /// @return whether the weapon is held by the player (i.e. its parent is a player actor).
    virtual bool isParentPlayer();
    virtual bool isParentNpc();
    /// @return the PodName parameter of the weapon's type-specific parameter object (SmallSword,
    ///         LargeSword or Spear), i.e. the name of the extra actor spawned by spawnExtraActor1.
    virtual const sead::SafeString& getPodName() const;
    /// @return the QuiverName parameter of the Bow parameter object, i.e. the name of the quiver
    ///         actor spawned by spawnExtraActor2.
    virtual const sead::SafeString& getQuiverName() const;
    /// @return whether the extra actor (pod or quiver) referenced by mExtraActorLink exists.
    virtual bool hasExtraActor() const;
    /// @return the extra actor (pod or quiver) referenced by mExtraActorLink, or null.
    virtual Actor* getExtraActor();
    /// Same as getExtraActor(); the Weapon class never overrides either of them.
    virtual Actor* getExtraActorMaybe();
    /// @return the node name the weapon is currently bound to: the held node name while the
    ///         weapon is held, the equipped node name otherwise.
    virtual const sead::SafeString& getBindNodeName();
    /// Writes the equip rotation offset of the weapon's parameter object into @a out.
    virtual void getEquipRotOffset(sead::Vector3f& out);
    /// Writes the equip translation offset of the weapon's parameter object into @a out.
    virtual void getEquipTransOffset(sead::Vector3f& out);
    /// Writes the hold rotation offset of the weapon's parameter object into @a out.
    virtual void getHoldRotOffset(sead::Vector3f& out);
    /// Writes the hold translation offset of the weapon's parameter object into @a out.
    virtual void getHoldTransOffset(sead::Vector3f& out);
    /// Writes the "affect rot offset shield" of the weapon's type-specific parameter object into
    /// @a out; the Grab variant of the parameter is used while the player is grabbing the weapon.
    virtual void getAffectRotOffsetShield(sead::Vector3f& out);
    /// Writes the "affect trans offset shield" of the weapon's type-specific parameter object into
    /// @a out; the Grab variant of the parameter is used while the player is grabbing the weapon.
    virtual void getAffectTransOffsetShield(sead::Vector3f& out);
    /// Writes the "affect rot offset bow" of the weapon's type-specific parameter object into
    /// @a out.
    virtual void getAffectRotOffsetBow(sead::Vector3f& out);
    /// Writes the "affect trans offset bow" of the weapon's type-specific parameter object into
    /// @a out.
    virtual void getAffectTransOffsetBow(sead::Vector3f& out);
    virtual bool equip(s32 index, BaseProc* actor, const char* node_name, const char* pod_node_name,
                       bool a, bool b);
    /// Unequips the weapon from its parent actor and clears its parent link.
    virtual bool unequip();
    /// Drops the weapon, detaching it from its parent actor and queueing it for the physical
    /// drop at @a pos.
    virtual bool drop(const sead::Vector3f* pos, bool a, bool b, void* c, bool d);
    /// Requests a drop at @a pos. @a vel is the velocity to give the weapon, @a spins selects
    /// whether the weapon is thrown with spin, @a from_hand whether it is dropped from the hand,
    /// @a drop_params is an optional drop parameters object (only read by prepareDrop) and
    /// @a flag is stored in the weapon's drop flags.
    /// @return whether the drop request was accepted.
    virtual bool requestDropAtPos(const sead::Vector3f& pos, const sead::Vector3f& vel, bool spins,
                                  bool from_hand, void* drop_params, bool flag);
    /// Requests that the weapon is dropped onto the porch at @a pos.
    virtual bool requestPorchDrop(const sead::Vector3f& pos);
    /// Requests that the weapon is thrown with the raw velocity @a vel.
    virtual bool requestThrowWithRawVelocity(const sead::Vector3f& vel);
    /// Clears the pending parent link and index, sets the attachment state to 3 and releases the
    /// optional weapon.
    virtual void clearParentMaybe();
    /// Acquires the parent link, stores the equipment index and the node names and sets the
    /// attachment state to 4.
    virtual void setParentMaybe(s32 index, BaseProc* parent, const char* node_name,
                                const char* pod_node_name);
    virtual void notifyPlayerWeaponBroken();
    /// Resets the weapon to the equipped state (state 0) when the damage calculation has been
    /// delegated to the parent and the weapon is not unequipping.
    virtual bool resetEquipState();
    /// @return whether the weapon has been thrown (and not yet released).
    /// The Weapon override tests the thrown flag, which onThrown sets and onReleased clears; the
    /// base stub always returns false.
    virtual bool isThrown();
    virtual bool isBowChargeActive();
    /// @return whether the attachment state is 0 (equipped).
    virtual bool isStateEquippedMaybe();
    /// @return whether the parent actor is responsible for this weapon's damage calculation.
    /// @note Not to be confused with the unrelated Weapon virtual of the same name (0x71002f1abc),
    /// which also tests the attachment state and the parent actor.
    virtual bool isDamageCalcDelegatedToParent();
    /// @return whether a drop of this weapon is pending.
    virtual bool isDropPending();
    /// @return whether the attachment state is 1 (unequipping).
    /// @note This is the base-only state test; the weapon-specific unequipping check is
    /// @ref isUnequipping.
    virtual bool isStateUnequipping();
    /// @return whether the attachment state is 2 (held).
    virtual bool isStateHeldMaybe();
    /// @return whether the attachment state is 3 (the parent link has been cleared).
    virtual bool isStateUnattachedMaybe();
    /// @return whether the attachment state is 4 (the parent link has been acquired).
    virtual bool isStateAttachedMaybe();
    /// @return whether the weapon was dropped from the hand of its parent actor.
    virtual bool isDropFromHand();
    /// @return whether the extra drop request flag (mDropFlag) is set.
    virtual bool isDropFlagMaybe();
    /// @return whether the weapon is unequipping (the Weapon override checks the weapon's own
    ///         unequipping state instead of the attachment state).
    virtual bool isUnequipping();
    virtual bool isParentGuardianMini();
    /// @return whether the weapon's type-specific parameter object exists and @a name is
    ///         non-empty.
    virtual bool hasParamMaybe(const sead::SafeString& name);
    /// Writes the name of the node this weapon should be bound to into @a out and returns whether
    /// a node name could be determined.
    virtual bool getBindMyNodeName(sead::BufferedSafeString* out);
    virtual void applyEquipRequestMaybe();
    /// Applies a queued drop request (see the request* helpers) and detaches the weapon.
    virtual bool applyDrop();
    virtual void detachFromParent();
    virtual void setNodeNameMaybe();
    /// Sets or clears bit 0 of the weapon's flag word.
    virtual void setEquipFlagMaybe(bool on);
    /// @return whether bit 0 of the weapon's flag word is set.
    virtual bool isEquipFlagSetMaybe();
    /// Same as uking::event::isActiveEventDemo000Or001Or002(); the Weapon override tail-jumps to
    /// it.
    virtual bool isActiveEventDemo000Or001Or002();
    /// @return whether the weapon is currently grabbed by Magnesis.
    /// The Weapon override forwards to its Magnesis component; the base stub returns false.
    virtual bool isMagneGrabbed();
    virtual void onPickedUp();
    virtual void onThrown();
    virtual void onReleased();
    virtual void setThrowVelocity(sead::Vector3f& vec);
    /// @note The name only describes the implementation (the stub returns false); the purpose is
    /// unknown.
    virtual bool isAlwaysFalseMaybe();
    virtual bool isWeaponOnGround();
    virtual bool isBgGroundHit();
    virtual bool isPlayerControlled();
    virtual bool hasChemicalEnergyForUse();
    virtual void setWakeUpState();
    virtual bool isShieldStowedOnPlayer();
    /// Writes the name of the node the parent player equips this weapon at into @a out.
    /// @return whether a node name was written.
    virtual bool getParentPlayerEquipNodeName(sead::BufferedSafeString* out);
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
    /// @return a flag byte of the weapon (read by the Weapon override); the base stub always
    ///         returns false.
    /// @note The name only describes the implementation; what the flag means is unknown.
    virtual bool isFlagMaybe();
    /// @return whether the parent player is fading out for a respawn; the Weapon override
    ///         tail-calls PlayerBase::isRespawnFadedOutMaybe after checking the parent is the
    ///         player.
    virtual bool isParentRespawnFadedOutMaybe();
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
    /// @return whether the extra actor (pod) spawned by spawnExtraActor1 is needed for @a holder.
    virtual bool shouldSpawnExtraActor1(Actor* holder);
    /// @return whether the extra actor (quiver) spawned by spawnExtraActor2 is needed for
    ///         @a holder.
    virtual bool shouldSpawnExtraActor2(Actor* holder);
    /// @note The name is a guess: the Weapon override only checks that the parent is the player,
    /// that its weapon type is 1 and that the weapon in the parent's first weapon slot is active.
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
    /// Writes the matrix the weapon is snapped to when it is dropped onto a porch into @a mtx.
    virtual void calcPorchDropMtx(const sead::Matrix34f& mtx, Actor* actor);
    virtual bool shouldKeepChildBulletOnDelete();

protected:
    void onEnterDelete_() override;

    // Helpers that are not part of the public interface.
    /// Clears the actor's deleted/invisible flags and resets the model's render flags.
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
    /// The equipment slot index of the weapon while it is equipped; -1 if not equipped.
    /* 0x91c */ s32 mEquipIndex = -1;
    /// Attachment state: 0 while equipped, 1 while unequipping, 2 while held,
    /// 3 once the parent link has been cleared, 4 once the parent link has been acquired,
    /// 0xff while not attached.
    /* 0x920 */ u8 mState = 0xff;
    /// Set while the parent actor is responsible for this weapon's damage calculation.
    /* 0x921 */ bool mDamageCalcDelegatedToParent = false;
    /// Drop request flags, filled in by the request*Drop helpers and read by applyDrop().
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
    /* 0x9f0 */ s32 mWeaponSlotIndex = -1;
    /// Bits of mFlags. The meaning of the bits is not fully known.
    enum Flag : u8 {
        /// Set while the weapon is equipped; read by isEquipFlagSetMaybe.
        IsEquipped = 0,
        /// While this is set and the weapon has a parent actor, postSensorCalc skips the attack
        /// event update for the weapon.
        ParentHandlesAttackEvent = 2,
    };
    /* 0x9f4 */ sead::BitFlag8 mFlags;
    /// The NpcEquipment slot (0..3) the weapon belongs to; indexes the NpcEquipment scale and
    /// offset parameters. -1 if unknown.
    /* 0x9f8 */ s32 mNpcEquipSlotIndex = -1;
    /* 0xa00 */ ModelBindInfo mModelBindInfo;
    /* 0xaa0 */ BaseProcHandle mExtraActorHandle;
    /* 0xab0 */ u8 _ab0 = 0;
};
KSYS_CHECK_SIZE_NX150(WeaponBase, 0xab8);

namespace acc {
/// Updates the weapon's model matrix with @a holder as the bind parent (0x7100efb63c).
void updateWeaponModelMatrix(const ActorLinkConstDataAccess& accessor, Actor* holder,
                             bool include_extra_actor);
}  // namespace acc

}  // namespace ksys::act
