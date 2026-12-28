#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <xlink2/xlink2HandleSLink.h>
#include "Game/Actor/System/actMessageReceiver8000033.h"
#include "Game/Actor/System/actMessageReceiverArrowHitShield.h"
#include "Game/Actor/System/actMessageReceiverRepairWeapon.h"
#include "Game/Actor/System/actMessageReceiverWeaponHitNoDamage.h"
#include "Game/Actor/actDropData.h"
#include "Game/Actor/actWeaponChemicalEnergy.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/System/VFR.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
class Chemical;
class InstParamPack;
namespace ai {
struct InlineParamPack;
}
}  // namespace ksys::act

namespace ksys::evt {
class OrderParam;
}

namespace ksys::res {
class GParamList;
}

namespace uking {
class MagneComponent;
}

namespace uking::ui {
class PouchItem;
}

namespace uking::act {

class ClothReactionUnit;
class DamageMgr;

/// @return the attack range of the weapon in slot @a weapon_idx, or 0 if there is none.
f32 getWeaponAttackRange(ksys::act::Actor* actor, s32 weapon_idx);

/// @return the weapon type id corresponding to the given actor profile, or -1 if it is not a
/// weapon profile.
s32 getWeaponTypeId(const sead::SafeString& profile);

/// Returns the equipment slot the weapon held by @a accessor is equipped in: 0 for swords and
/// other right-hand weapons, 1 for shields and 2 for bows.
s32 getEquipSlotFromWeaponAcc(const ksys::act::ActorLinkConstDataAccess& accessor);

enum class WeaponModifier : u32 {
    None = 0,
    /// Attack Up (swords and bows)
    AddAtk = 0x1,
    /// Durability Up
    AddLife = 0x2,

    /// Critical Hit (swords)
    AddCrit = 0x4,
    /// Long Throw (swords)
    AddThrow = 0x8,

    /// Multi-shot (bows)
    AddSpreadFire = 0x10,
    /// ??? (bows)
    AddZoomRapid = 0x20,
    /// Quick Shot (bows)
    AddRapidFire = 0x40,

    /// Unused bonus type (shields)
    AddSurfMaster = 0x80,
    /// Shield Guard Up (shields)
    AddGuard = 0x100,

    /// Whether this is a yellow tier (PoweredSharp) modifier.
    IsYellow = 0x80000000,
};

struct WeaponModifierRanges;

struct WeaponModifierInfo {
    WeaponModifierInfo() : value() {}
    explicit WeaponModifierInfo(const ui::PouchItem& item);
    void fromItem(const ui::PouchItem& item);

    int getAddLife() const;
    static int getLifeMultiplier();

    void loadPorchSwordFlag(int idx);
    void loadPorchShieldFlag(int idx);
    void loadPorchBowFlag(int idx);

    void savePorchSwordFlag(int idx) const;
    void savePorchShieldFlag(int idx) const;
    void savePorchBowFlag(int idx) const;

    void loadEquipStandSwordFlag(int idx);
    void loadEquipStandShieldFlag(int idx);
    void loadEquipStandBowFlag(int idx);

    void saveEquipStandSwordFlag(int idx) const;
    void saveEquipStandShieldFlag(int idx) const;
    void saveEquipStandBowFlag(int idx) const;

    void addModifierParams(ksys::act::InstParamPack& params) const;
    void set(u32 type_, u32 value_);
    static void addModifierParams(WeaponModifierInfo* self, ksys::evt::OrderParam& params);
    static void addModifierParams(WeaponModifierInfo* self, ksys::act::ai::InlineParamPack& params);

    bool pickRandomBlueModifierAmiibo(const sead::SafeString& actor);
    bool pickRandomYellowModifierAmiibo(const sead::SafeString& actor);
    bool pickRandomModifierAmiibo(const WeaponModifierRanges& ranges);

    bool pickRandomModifier(const WeaponModifierRanges& ranges);

    bool pickRandomBlueModifierTbox(const sead::SafeString& actor);
    bool pickRandomYellowModifierTbox(const sead::SafeString& actor);

    bool pickRandomBlueModifierActor(const ksys::act::ActorLinkConstDataAccess& acc);
    bool pickRandomYellowModifierActor(const ksys::act::ActorLinkConstDataAccess& acc);

    void setModifier(WeaponModifier modifier, s32 value_) {
        flags.setDirect((flags.getDirect() & u32(WeaponModifier::IsYellow)) | u32(modifier));
        value = value_;
    }

    void setModifierFloat(WeaponModifier modifier, f32 value_) {
        flags.setDirect((flags.getDirect() & u32(WeaponModifier::IsYellow)) | u32(modifier));
        value = value_ * 1000.0f;
    }

    sead::TypedBitFlag<WeaponModifier> flags;
    s32 value;
};

struct WeaponModifierRanges {
    bool loadTierBlue(const sead::SafeString& actor);
    bool loadTierYellow(const sead::SafeString& actor);

    bool loadTierBlue(const ksys::res::GParamList& gparamlist);
    bool loadTierYellow(const ksys::res::GParamList& gparamlist);

    WeaponModifier getRandomModifier() const;
    bool isConfigValid() const;

    int addAtkMin = 0;
    int addAtkMax = 0;
    int addLifeMin = 0;
    int addLifeMax = 0;
    bool addCrit = false;
    int addGuardMin = 0;
    int addGuardMax = 0;
    float addThrowMin = 1.0;
    float addThrowMax = 1.0;
    bool addSpreadFire = false;
    bool addZoomRapid = false;
    float addRapidFireMin = 1.0;
    float addRapidFireMax = 1.0;
    bool addSurfMaster = false;
    bool isTierYellow = false;
};

// TODO: complete the Weapon class; only the members used by decompiled code are declared so far.
class Weapon : public ksys::act::WeaponBase {
    SEAD_RTTI_OVERRIDE(Weapon, ksys::act::WeaponBase)
public:
    /// Describes an action that an equipped weapon should perform.
    struct ActionRequest {
        s32 action = -1;               // 0x00
        s32 action_arg = 0;            // 0x04
        sead::Vector3f pos{0, 0, 0};   // 0x08
        sead::Vector3f dir{0, 0, 0};   // 0x14
        ksys::act::BaseProcLink link;  // 0x20
        f32 value = 1.0f;              // 0x30
        f32 rate = 1.0f;               // 0x34
        s32 index = -1;                // 0x38
        u8 flag = 0;                   // 0x3c
        u64 user_data = 0;             // 0x40
    };
    KSYS_CHECK_SIZE_NX150(ActionRequest, 0x48);

    /// Copies a request into the weapon's pending action under its lock (0x71002eda38).
    void setActionRequest(const ActionRequest& request);

    /// Returns the weapon type of the weapon held by the actor referenced by @a accessor.
    /// The body (0x71002f0258) has not been decompiled yet; only its signature is known.
    static s32 getWeaponType(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the weapon held by the actor referenced by @a accessor has a parent actor.
    /// The body (0x71002ef980) has not been decompiled yet; only its signature is known.
    static bool hasParentActor(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the weapon held by the actor referenced by @a accessor forbids the
    /// attention signal. The body (0x71002f1228) has not been decompiled yet; only its signature
    /// is known.
    static bool checkForbidAttentionSignal(const ksys::act::ActorLinkConstDataAccess& accessor);

    using ksys::act::WeaponBase::isShield;
    /// Tests the weapon accessed through a holder's slot (0x71002efb9c).
    static bool isShield(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the weapon held by the actor referenced by @a accessor has hit an enemy.
    /// The body (0x71002f1324) has not been decompiled yet; only its signature is known.
    static bool isHitEnemy(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Checks whether the weapon's chemical element is burning (0x71002e9a50).
    bool isBurning();

    bool isBow() override;

    /// @return whether the weapon is a multi-shot bow (fires several arrows at once).
    /// The body (0x71002ea0d4) has not been decompiled yet; only its signature is known.
    bool isBowMultiShot();
    /// @return whether the weapon is a rapid-fire bow.
    /// The body (0x71002ea16c) has not been decompiled yet; only its signature is known.
    bool isBowRapidFire();
    /// @return the number of arrows a multi-shot bow fires at once.
    /// The body (0x71002ea124) has not been decompiled yet; only its signature is known.
    s32 getBowLeadShotNum();
    /// @return the number of arrows a rapid-fire bow fires per burst.
    /// The body (0x71002ea1a8) has not been decompiled yet; only its signature is known.
    s32 getBowRapidFireNum();
    /// Writes the name of the arrow actor that the bow fires into @a out.
    /// @return whether a valid arrow name was written.
    /// The body (0x71002ee1f0) has not been decompiled yet; only its signature is known.
    bool bowGetArrowName(sead::BufferedSafeString* out);

    const sead::Vector3f& getAttackDirMaybe() const;
    const sead::Vector3f& getAttackPosMaybe() const;

    /// Sets up the candidate attack rigid bodies of the weapon.
    /// @param use_throw_body whether the weapon may also use its throw attack body.
    void initAtkBodies(bool use_throw_body);

    /// @return the attack power of the weapon when it is used by @a actor, including the
    /// attack power bonuses granted by the weapon's modifiers.
    /// The body (0x71002e88d8) has not been decompiled yet; only its signature is known.
    s32 getEffectiveAttackPower(ksys::act::Actor* actor);

    /// @return whether the weapon is the Master Sword in its true form.
    bool isTrueFormMasterSword();

    /// @return whether an arrow is being loaded or is nocked (bows only).
    bool isArrowLoadingOrNocked();

    /// Performs the weapon's attack: updates the chemical element state and the attack rigid
    /// body, and cuts grass when the attack body touches it.
    void doAttackMaybe();

    /// Queues a change to the weapon's chemical state.
    void setChemicalRequest(const s32& request);

    /// Syncs the model color, opacity, ice ratio and warp effect of the weapon with the model
    /// state of its parent actor.
    void syncModelStateFromParent();

    /// Notifies the weapon's parent actor (usually the player) that it has received the weapon.
    /// The body (0x71002ee8b0) has not been decompiled yet; only its signature is known.
    void sendGetWeaponMsgToParentPlayer();

    /// Updates the transform of the attack SLink event from the weapon's rigid body.
    /// The body (0x71002e5874) has not been decompiled yet; only its signature is known.
    void updateAttackSLinkTransform();
    /// Updates the sound parameters of the attack SLink event from the weapon's velocity.
    /// The body (0x71002e5a60) has not been decompiled yet; only its signature is known.
    void updateAttackSLinkSound();

    /// Computes the scale the weapon is displayed with from the equipment scale of the NPC or
    /// enemy that the weapon is bound to through its model bind info.
    void updateScaleForBoundNpcOrEnemy();

    /// Computes the scale the weapon is displayed with from the equipment scale of its holder.
    void updateScaleForHolder();

    /// Recomputes the weapon flags and the model and physics state for this frame.
    void preCalc() override;
    /// Updates the weapon state after the frame's calculations are done.
    void postCalc() override;

    /// Updates the weapon after its sensors have run: updates the chemical element and the
    /// attack SLink for the weapon's current action.
    void postSensorCalc() override;
    /// Emits the attack SLink event that corresponds to @a action_name, or nothing if the
    /// weapon's parent is not the player.
    void emitAttackSLink(const sead::SafeString& action_name);
    /// Updates the weapon's speed XLink property and then refreshes the weapon's effects.
    void refreshEffects() override;
    /// Adds the weapon's AddLife modifier to the actor's max HP.
    s32 getMaxHp() override;
    /// Returns the drop data of the weapon, or null if it cannot drop items.
    DropData* getDropData() override;

    /// Overrides WeaponBase::equip; clears the drop parent link and flags the weapon for a LOD
    /// update when the equip succeeds.
    bool equip(s32 index, BaseProc* actor, const char* node_name, const char* pod_node_name, bool a,
               bool b) override;
    /// Overrides WeaponBase::unequip; clears the drop parent link and flags the weapon for a LOD
    /// update when the unequip succeeds.
    bool unequip() override;
    /// Overrides WeaponBase::drop; prepares the drop and then drops the weapon at @a pos.
    bool drop(const sead::Vector3f* pos, bool a, bool b, void* c, bool d) override;

    /// Stores the drop parameters and updates the weapon's drop state before a drop request is
    /// applied.
    void prepareDrop(const sead::Vector3f* pos, bool a, bool b, void* drop_params, bool d);

    /// Removes the weapon's throw rigid body from the world when the weapon has broken.
    virtual void removePhysicsBodyIfBroken();
    /// Handles a broken weapon: updates its life and emits the weapon break SLink event.
    virtual void m252_break();
    /// Disables or enables the parent-directed lightning energy of the weapon's chemical.
    void updateNoStrikeLightningFromParent();

    /// Writes the weapon's model color and updates the color of the model's calc child.
    void setModelColor(const sead::Color4f& color);
    /// Sets the model opacity of the weapon (and of its arrow, if it has one).
    void setModelOpacityWithArrow(f32 opacity);
    /// Sets the ice ratio of the weapon's model and of the models linked to it.
    void setModelIceRatio(f32 ratio);
    /// Sets the warp effect value of the model's calc child, if it has one.
    void setWarpEffectValueWithCalcChild(f32 value);
    /// Applies the pending opacity fade request (see requestOpacityFade).
    void applyOpacityFadeRequest();

    /// Executes the pending shockwave attack request (action 8).
    void doShockwaveAttackMaybe();
    /// Applies the pending attack parameters to the attack rigid body.
    void applyPendingAtkParamsMaybe();
    /// Cuts the grass that the attack rigid body is touching.
    void cutGrassOnAttack();

    /// Flags stored in mStateFlags.
    enum class Flag : u16 {
        /// WeaponThrowerSelector tests this flag and the attack body, not IsThrown.
        ThrowActive = 0x2,
        /// Set in postCalc while isHeld(). isHeld() returns it while the weapon is in the held
        /// attachment state.
        IsHeld = 0x4,
        /// Read by isThrown().
        IsThrown = 0x8,
        /// Set by detachFromParent(); cleared when the weapon is equipped or dropped. The player
        /// equipment scale is used while it is set even if the weapon has no parent actor.
        IsDetached = 0x10,
        /// Set in preCalc while the holder should use the weapon's "in use" state: for bows
        /// while the arrow is not loading, otherwise while the holder is the player and the
        /// requested action is 2 or 3. Read by uking::ai (0x71005d83c8).
        InUseMaybe = 0x40,
        /// Set by uking::ai::BowEquiped while the bow is drawing an arrow; read by
        /// isArrowLoadingOrNocked().
        ArrowLoading = 0x80,
        /// Set by onReleased() and by the attack code while the weapon was thrown.
        WasThrown = 0x400,
        /// Set when the weapon's model render options need to be applied; cleared by
        /// postSensorCalc once they have been.
        ModelOptionsPendingMaybe = 0x800,
    };

    /// Fields in [0xab8, 0xaf8) have not been decompiled yet.
    u8 _ab8[0x44];
    /// The action requested by the last call to setActionRequest().
    /* 0xaf8 */ s32 mAction = -1;
    /* 0xafc */ s32 mActionArg = 0;
    /* 0xb00 */ sead::Vector3f mActionPos{0, 0, 0};
    /* 0xb0c */ sead::Vector3f mActionDir{0, 0, 0};
    /* 0xb18 */ ksys::act::BaseProcLink mActionLink;
    /* 0xb28 */ f32 mActionValue = 1.0f;
    /* 0xb2c */ f32 mActionRate = 1.0f;
    /* 0xb30 */ s32 mActionIndex = -1;
    /* 0xb34 */ u8 mActionFlag = 0;
    /* 0xb38 */ u64 mActionUserData = 0;
    /// Set by setActionRequest() and cleared once the request has been handled.
    /* 0xb40 */ bool mActionPending = false;
    /// Fields in [0xb41, 0xbd0) have not been decompiled yet.
    u8 _b41[0xbd0 - 0xb41];
    /// Number of components used to compute the "uk_mimicly_ratio" material parameter.
    /* 0xbd0 */ u32 mMimiclyCount = 0;
    /// Scale applied on top of the mimicly component count when computing the
    /// "uk_mimicly_ratio" material parameter.
    /* 0xbd4 */ f32 mMimiclyScale = 0.0f;
    /// Set when the mimicly ratio should be applied to the weapon's model in postSensorCalc.
    /* 0xbd8 */ bool mMimiclyPending = false;
    /// Fields in [0xbd9, 0xc20) have not been decompiled yet.
    u8 _bd9[0xc20 - 0xbd9];
    /// Pending weapon action set by setEquippedWeaponPendingData(); applied (and
    /// mPendingDataSet cleared) by applyPendingAtkParamsMaybe or by the equipped weapon's action.
    /* 0xc20 */ WeaponBase::PendingData mPendingData;
    /// Set while mPendingData holds a request that has not been applied yet.
    /* 0xc4c */ bool mPendingDataSet = false;
    /// Fields in [0xc4d, 0xce0) have not been decompiled yet.
    u8 _c4d[0xce0 - 0xc4d];
    /// Set by requestOpacityFade() and cleared by applyOpacityFadeRequest().
    /* 0xce0 */ bool mOpacityFadeRequested = false;
    /// Fields in [0xce1, 0xcf0) have not been decompiled yet.
    u8 _ce1[0xcf0 - 0xce1];
    /// The kind of weapon (see EquipDisplayCreate::calc_); -1 if unknown.
    /* 0xcf0 */ s32 mWeaponType = -1;
    /// Fields in [0xcf4, 0xcfc) have not been decompiled yet.
    u8 _cf4[8];
    /// Attack flags. Bit 4 is passed to Rumble::__auto0 by postSensorCalc when a hit is
    /// registered against the weapon's parent.
    /* 0xcfc */ sead::BitFlag8 mAttackFlags;
    /// Fields in [0xcfd, 0xd38) have not been decompiled yet.
    u8 _cfd[0xd38 - 0xcfd];
    /// The chemical energy of the weapon, if it has any; created in prepareInit_.
    /* 0xd38 */ WeaponChemicalEnergy* mChemicalEnergy = nullptr;
    /// Fields in [0xd40, 0xd54) have not been decompiled yet.
    u8 _d40[0x14];
    /// Model effect state derived from the requested action in postCalc(); 0 if none, 1 for
    /// action 3 and 2 for action 4. The model effect setters only apply while it is 1 or 2.
    /* 0xd54 */ s32 mModelEffectState = 0;
    /// Fields in [0xd58, 0xd5c) have not been decompiled yet.
    u8 _d58[4];
    /// The scale of the weapon itself; the holder's equipment scale is applied on top of it.
    /* 0xd5c */ sead::Vector3f mWeaponScale{1, 1, 1};

    /// The attack rigid body that the weapon is currently using.
    /* 0xd68 */ ksys::phys::RigidBody* mAtkBody = nullptr;
    /// Candidate attack rigid body used when the weapon is held by the player.
    /* 0xd70 */ ksys::phys::RigidBody* mAtkPlayerBody = nullptr;
    /// Candidate attack rigid body used when the weapon is held by an enemy.
    /* 0xd78 */ ksys::phys::RigidBody* mAtkEnemyBody = nullptr;
    /// Candidate attack rigid body used when the weapon is held by an NPC.
    /* 0xd80 */ ksys::phys::RigidBody* mAtkNPCBody = nullptr;
    /// Fields in [0xd88, 0xd90) have not been decompiled yet.
    u8 _d88[8];
    /// The weapon's Magnesis component.
    /* 0xd90 */ uking::MagneComponent* mMagneComponent = nullptr;
    /// Fields in [0xd98, 0xe28) have not been decompiled yet.
    u8 _d98[0xe28 - 0xd98];
    /// The weapon's damage manager.
    /* 0xe28 */ DamageMgr* mDamageMgr = nullptr;
    /// Fields in [0xe30, 0xe50) have not been decompiled yet.
    u8 _e30[0xe50 - 0xe30];
    /// Weapon state flags; see Flag.
    /* 0xe50 */ sead::TypedBitFlag<Flag> mStateFlags;
    /// Hold offset change flags; bit 0 is returned by hasHoldOffsetChanged(). Cleared by
    /// postCalc() once the hold offset change has been applied.
    /* 0xe52 */ u16 mHoldOffsetChangeFlags = 0;
    /// Fields in [0xe54, 0xe78) have not been decompiled yet.
    u8 _e54[0xe78 - 0xe54];
    /// Receives the weapon repair message; its payload is the weapon to repair.
    /* 0xe78 */ MessageReceiverRepairWeapon mRepairWeaponReceiver;
    /// Receives message 0x08000033.
    /* 0xeb0 */ MessageReceiver8000033 mSomeReceiver;
    /// Receives the "weapon hit but dealt no damage" message.
    /* 0xee8 */ MessageReceiverWeaponHitNoDamage mWeaponHitNoDamageReceiver;
    /// Receives the "arrow hit the shield" message.
    /* 0xf20 */ MessageReceiverArrowHitShield mArrowHitShieldReceiver;
    /// Cleared at the start of every postSensorCalc.
    /* 0xf58 */ u8 mResetFlag = 0;
    /// Fields in [0xf59, 0xf60) have not been decompiled yet.
    u8 _f59[0xf60 - 0xf59];
    /// The link to the weapon's parent at the time the drop was prepared; cleared when the
    /// weapon is equipped or unequipped.
    /* 0xf60 */ ksys::act::BaseProcLink mDropParentLink;
    /// Fields in [0xf70, 0xf73) have not been decompiled yet.
    u8 _f70[0xf73 - 0xf70];
    /// Set by onHolderDeleteRequested(); while it is set the weapon's calculations and model
    /// state updates are skipped.
    /* 0xf73 */ bool mHolderDeleted = false;
    /// Fields in [0xf74, 0xf90) have not been decompiled yet.
    u8 _f74[0xf90 - 0xf74];
    /// The drop data of the weapon, or null if the weapon cannot drop items.
    /* 0xf90 */ DropData* mDropData = nullptr;
    /// The modifiers applied to the weapon (attack up, durability up, ...).
    /* 0xf98 */ WeaponModifierInfo mWeaponModifierInfo;
    /// Fields in [0xfa0, 0xfca) have not been decompiled yet.
    u8 _fa0[0xfca - 0xfa0];
    /// Cleared at the start of every postSensorCalc; never set to a non-zero value by any
    /// decompiled function, so its purpose is unknown.
    /* 0xfca */ bool mPostSensorFlags = false;
    /// Fields in [0xfcb, 0xfd0) have not been decompiled yet.
    u8 _fcb[0xfd0 - 0xfcb];
    /// The rigid body used by the weapon while it is thrown.
    /* 0xfd0 */ ksys::phys::RigidBody* mThrowRigidBody = nullptr;
    /// Fields in [0xfd8, 0xfe0) have not been decompiled yet.
    u8 _fd8[0xfe0 - 0xfd8];
    /// The set of cloth reactions driven by the weapon's state.
    /* 0xfe0 */ ClothReactionUnit* mClothReactionUnit = nullptr;
    /// Fields in [0xfe8, 0xfec) have not been decompiled yet.
    u8 _fe8[0xfec - 0xfe8];
    /// The weapon's speed at the end of the previous frame, used to update the attack SLink.
    /* 0xfec */ f32 mLastSpeed = 0.0f;
    /// The SLink event that was emitted for the weapon's most recent attack.
    /* 0xff0 */ xlink2::HandleSLink mAttackSLink;
    /// The weapon's size category (1 = small, 2 = middle, 3 = large).
    /* 0x1000 */ s32 mWeaponSize = 0;
    /// Random value in [-1, 1) used to vary the attack SLink.
    /* 0x1004 */ f32 mAttackSLinkRandom = 0.0f;
    /// Fields in [0x1008, 0x1014) have not been decompiled yet.
    u8 _1008[0x1014 - 0x1008];
    /// Counter of the frames since an arrow hit the weapon while it was held by the player.
    /* 0x1014 */ u8 mArrowHitShieldFrameCount = 0;
    /// Fields in [0x1015, 0x102c) have not been decompiled yet.
    u8 _1015[0x102c - 0x1015];
    /// Lerp rate used when the scale is interpolated towards the holder's equipment scale.
    /* 0x102c */ f32 mScaleLerpRate = 0.0f;
    /// Fields in [0x1030, 0x1038) have not been decompiled yet.
    u8 _1030[0x1038 - 0x1030];
};
KSYS_CHECK_SIZE_NX150(Weapon, 0x1038);

}  // namespace uking::act
