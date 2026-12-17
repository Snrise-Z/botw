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
class OptionalWeapon;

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
    /// @return whether the parent link refers to an actor.
    virtual bool isParentActor();
    /// @return whether the weapon is held by a player that is grabbing it.
    virtual bool isParentPlayerGrabHoldMaybe();
    /// @return whether the player holding the weapon is squatting.
    virtual bool isParentPlayerSquatting();
    /// @return whether the weapon is held by the player (i.e. its parent is a player actor).
    virtual bool isParentPlayer();
    /// @return whether the weapon is held by a non-player character.
    virtual bool isParentNpc();
    /// @return the name of the pod (scabbard) actor used by melee weapons.
    virtual const sead::SafeString& getPodName() const;
    /// @return the name of the quiver actor used by bows.
    virtual const sead::SafeString& getQuiverName() const;
    /// @return whether the extra actor spawned by spawnExtraActor1()/spawnExtraActor2() exists.
    virtual bool hasExtraActor() const;
    /// @return the extra actor (an OptionalWeapon), or nullptr if there is none.
    virtual OptionalWeapon* getExtraActor();
    /// Same as getExtraActor(), but also valid while the actor is calculating.
    virtual OptionalWeapon* getExtraActorMaybe();
    /// @return the name of the node the weapon is attached to.
    virtual const sead::SafeString& getAttachNodeName();
    /// Writes the weapon's equip rotation offset into @a out.
    virtual void getEquipRotOffset(sead::Vector3f& out);
    /// Writes the weapon's equip translation offset into @a out.
    virtual void getEquipTransOffset(sead::Vector3f& out);
    /// Writes the weapon's hold rotation offset into @a out.
    virtual void getHoldRotOffset(sead::Vector3f& out);
    /// Writes the weapon's hold translation offset into @a out.
    virtual void getHoldTransOffset(sead::Vector3f& out);
    /// Writes the NPC hold translation offset into @a out.
    virtual void getNPCHoldTransOffset(sead::Vector3f& out);
    /// Writes the NPC hold rotation offset into @a out.
    virtual void getNPCHoldRotOffset(sead::Vector3f& out);
    /// Writes the NPC equip translation offset into @a out.
    virtual void getNPCEquipTransOffset(sead::Vector3f& out);
    /// Writes the NPC equip rotation offset into @a out.
    virtual void getNPCEquipRotOffset(sead::Vector3f& out);
    virtual bool equip(s32 index, BaseProc* actor, const char* node_name, const char* pod_node_name,
                       bool a, bool b);
    /// Unequips the weapon from its parent actor and clears its parent link.
    virtual bool unequip();
    /// Drops the weapon, detaching it from its parent actor and queueing it for the physical
    /// drop at @a pos.
    virtual bool drop(const sead::Vector3f* pos, bool a, bool b, void* c, bool d);
    /// Queues a drop at @a pos; the request is applied by applyDrop().
    virtual bool requestDropAtPos(const sead::Vector3f& pos, const sead::Vector3f& vel, bool a,
                                  bool b, void* c, bool d);
    /// Queues a drop from the porch; the request is applied by applyDrop().
    virtual bool requestPorchDrop(const sead::Vector3f& pos);
    /// Queues a throw using the stored drop velocity; the request is applied by applyDrop().
    virtual bool requestThrowWithRawVelocity(const sead::Vector3f& pos);
    /// Marks the weapon as detached from its parent (state 3).
    virtual void setDetachedState();
    /// Attaches the weapon to @a proc and stores the node names (state 4).
    virtual void setParentAndNodeNames(s32 index, BaseProc* proc, const char* node_name,
                                       const char* pod_node_name);
    virtual void notifyPlayerWeaponBroken();
    /// Resets the weapon to the equipped state (state 0) unless it has been delegated or is
    /// currently unequipping.
    virtual bool resetEquipState();
    /// @return whether the weapon has been thrown (and not yet re-equipped or dropped).
    virtual bool isThrown();
    virtual bool isBowChargeActive();
    /// @return whether the weapon is equipped (state 0).
    virtual bool isEquipped();
    virtual bool isDamageCalcDelegatedToParent();
    virtual bool isDropPending();
    /// @return whether the weapon is currently being unequipped (state 1).
    virtual bool isUnequipping();
    /// @return whether the weapon is held by its parent (state 2).
    virtual bool isHeldByState();
    /// @return whether the weapon is detached from its parent (state 3).
    virtual bool isDetached();
    /// @return whether the weapon is attached to its parent (state 4).
    virtual bool isAttached();
    virtual bool isDropFromHand();
    virtual bool isThrowRequested();
    /// @return whether the weapon should be treated as unequipping: either it is unequipping, or
    /// it is held while the parent's action sequence is playing the unequip animation.
    virtual bool isUnequippingMaybe();
    virtual bool isParentGuardianMini();
    virtual bool hasBindMyNodeName();
    virtual const sead::SafeString& getBindMyNodeName();
    virtual void applyEquipRequestMaybe();
    /// Applies a queued drop request (see the request* helpers) and detaches the weapon.
    virtual bool applyDrop();
    virtual void detachFromParent();
    virtual bool attachToParent();
    virtual void setFlag(bool on);
    virtual bool isFlagSet();
    virtual bool isActiveEventDemo000To002();
    virtual bool releaseModel();
    virtual void onPickedUp();
    virtual void onThrown();
    virtual void onReleased();
    virtual void setThrowVelocity(sead::Vector3f& vel);
    virtual bool canBePickedUp();
    /// @return whether the weapon is touching the ground.
    virtual bool isWeaponOnGround();
    virtual bool isBgGroundHit();
    virtual bool isPlayerControlled();
    virtual bool hasChemicalEnergyForUse();
    virtual void setWakeUpState();
    virtual bool isShieldStowedOnPlayer();
    virtual const sead::SafeString& getParentPlayerEquipNodeName();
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
    virtual bool isDrawn();
    virtual bool isParentHolding();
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
    /// @return whether the weapon is a throwing weapon (e.g. a boomerang).
    virtual bool isThrowingWeapon();
    virtual bool hasPodName();
    virtual bool hasQuiverName();
    virtual bool isParentHoldingDrawnWeapon();
    virtual void getParentWeaponAffectRotOffsetShield(sead::Vector3f& out);
    virtual void getParentWeaponAffectTransOffsetShield(sead::Vector3f& out);
    virtual void getParentWeaponAffectRotOffsetBow(sead::Vector3f& out);
    virtual void getParentWeaponAffectTransOffsetBow(sead::Vector3f& out);
    virtual void addParentHorseRiderWeaponTransOffsetMaybe(sead::Vector3f& out);
    virtual void getSquatPlayerHoldTransAddOffset(sead::Vector3f& out);
    virtual void getSquatPlayerHoldRotAddOffset(sead::Vector3f& out);
    virtual void getParentArmorAffectTransOffsetShield(sead::Vector3f& out);
    virtual void getParentArmorAffectRotOffsetShield(sead::Vector3f& out);
    virtual void calcPorchDropMtx(const sead::Matrix34f& mtx, Actor* actor);
    virtual bool shouldKeepChildBulletOnDelete(Actor* actor);

protected:
    void onEnterDelete_() override;

    // Helpers that are not part of the public interface.
    /// Makes the weapon's model visible again and re-enables depth-shadow rendering when the
    /// weapon leaves the player's hands.
    void showModel();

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
    /* 0x91c */ s32 mEquipIndex = -1;
    /// Attachment state: 0 while equipped, 1 while unequipped, 2 while held, 3 while detached,
    /// 4 while attached, 0xff while not attached.
    /* 0x920 */ u8 mState = 0xff;
    /// Set while the parent actor is responsible for this weapon's damage calculation.
    /* 0x921 */ bool mDamageCalcDelegatedToParent = false;
    /// Drop request flags, filled in by the request*Drop helpers and read by applyDrop().
    /* 0x922 */ bool mDropFromHand = false;
    /* 0x923 */ bool mThrowRequested = false;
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
    /* 0x968 */ sead::FixedSafeString<32> _968;
    /* 0x9a0 */ sead::FixedSafeString<32> _9a0;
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
