#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "Game/Actor/System/actMessageReceiverRepairWeapon.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/VFR.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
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

namespace act {
class ClothReactionUnit;
}
}  // namespace uking

namespace uking::ui {
class PouchItem;
}

namespace uking::act {

/// @return the attack range of the weapon in slot @a weapon_idx, or 0 if there is none.
f32 getWeaponAttackRange(ksys::act::Actor* actor, s32 weapon_idx);

/// @return the weapon type id corresponding to the given actor profile, or -1 if it is not a
/// weapon profile.
s32 getWeaponTypeId(const sead::SafeString& profile);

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

/// State used by resetWeaponOnOffASByHeldStateMaybe().
struct WeaponOnOffAS {
    class Weapon* weapon = nullptr;  // 0x00
    u64 _08 = 0;                     // 0x08
    bool _10 = false;                // 0x10
    bool _11 = false;                // 0x11
    u8 _12[0x0e]{};                  // 0x12
};
KSYS_CHECK_SIZE_NX150(WeaponOnOffAS, 0x20);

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

    /// Sets up the candidate attack rigid bodies of the weapon.
    /// @param use_throw_body whether the weapon may also use its throw attack body.
    void initAtkBodies(bool use_throw_body);

    void onEnterCalcInit() override;
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;

    /// Applies the chemical state that was requested while the chemical stuff was unavailable.
    void applyPendingChemicalState();
    /// Updates the flags that describe how the weapon's hold offset should change.
    void updateHoldOffsetChangeFlagsMaybe();

    /// Fields in [0xab8, 0xb88) have not been decompiled yet.
    alignas(8) u8 _ab8[0xd0];
    /// The chemical state that applyPendingChemicalState() should apply.
    /* 0xb88 */ s32 mPendingChemicalState = -1;
    /// Set while a chemical state change is pending.
    /* 0xb8c */ bool mHasPendingChemicalState = false;
    u8 _b8d[0x15f];

    /// Scale factor applied to the model while it is set up; -1 if there is no scale.
    /* 0xcec */ s32 mModelScale = -1;
    /// The kind of weapon (see EquipDisplayCreate::calc_); -1 if unknown.
    /* 0xcf0 */ s32 mWeaponType = -1;
    u8 _cf4[0x24];

    /// Handle for the shockwave actors the weapon can spawn.
    /* 0xd18 */ ksys::act::BaseProcHandle mShockwaveHandle;
    alignas(8) u8 _d28[8];
    /// Handle for the electric water ball the weapon can spawn; may be null.
    /* 0xd30 */ ksys::act::BaseProcHandle* mElectricWaterBallHandle = nullptr;
    alignas(8) u8 _d38[0x20];

    /// Set while the model's bone local matrices still have to be cleared.
    /* 0xd58 */ bool mBoneLocalMatrixDirty = false;
    u8 _d59[0xf];

    /// The attack rigid body that the weapon is currently using.
    /* 0xd68 */ ksys::phys::RigidBody* mAtkBody = nullptr;
    /// Candidate attack rigid body used when the weapon is held by the player.
    /* 0xd70 */ ksys::phys::RigidBody* mAtkPlayerBody = nullptr;
    /// Candidate attack rigid body used when the weapon is held by an enemy.
    /* 0xd78 */ ksys::phys::RigidBody* mAtkEnemyBody = nullptr;
    /// Candidate attack rigid body used when the weapon is held by an NPC.
    /* 0xd80 */ ksys::phys::RigidBody* mAtkNPCBody = nullptr;
    alignas(8) u8 _d88[8];

    /// The magnesis component of the weapon; null if the weapon cannot be grabbed.
    /* 0xd90 */ uking::MagneComponent* mMagneComponent = nullptr;
    alignas(8) u8 _d98[0x98];

    /// Delegate that emits the weapon's blink effect.
    /* 0xe30 */ alignas(8) u8 _e30[0x18];
    alignas(8) u8 _e48[8];

    /// Weapon flags; bit 0x20 is set while the weapon is grabbed with magnesis.
    /* 0xe50 */ u16 mFlags = 0;
    /// Flags describing how the weapon's hold offset changed this frame.
    /* 0xe52 */ u16 mHoldOffsetChangeFlags = 0;
    u8 _e54[4];

    /// Name of the actor holding the weapon, or of the weapon's parent.
    /* 0xe58 */ sead::SafeString mParentName;
    /* 0xe68 */ sead::SafeString mOwnerName;
    /// Receiver for the "repair weapon" message.
    /* 0xe78 */ MessageReceiverRepairWeapon mRepairWeapon;
    alignas(8) u8 _eb0[0xc2];

    /// Set while the weapon's weapon-common parameters should be rerolled.
    /* 0xf72 */ bool mShouldRerollModifier = false;
    u8 _f73[5]{};
    /// Set by resetWeaponOnOffASByHeldStateMaybe().
    /* 0xf78 */ WeaponOnOffAS mOnOffAS;
    /// The weapon's modifier (attack up, durability up, ...).
    /* 0xf98 */ WeaponModifierInfo mModifierInfo;
    alignas(8) u8 _fa0[0x28];

    /* 0xfc8 */ bool _fc8 = false;
    u8 _fc9[0x17]{};
    /// Cloth reaction collidables driven from the weapon's bones; null if not configured.
    /* 0xfe0 */ ClothReactionUnit* mClothReaction = nullptr;
    /// Set while the cloth reaction collidables have been deactivated.
    /* 0xfe8 */ bool mClothReactionDisabled = false;
    u8 _fe9[0x43]{};
    /// Lerp factor used when the weapon's scale is updated.
    /* 0x102c */ f32 mScaleLerpRate = 0.0f;
    u8 _1030[8]{};
};
KSYS_CHECK_SIZE_NX150(Weapon, 0x1038);

/// Sets the contact layer of the actor's "Tgt" sensor body to query-only.
void setTgtBodyContactLayerSensorQueryOnly(ksys::act::Actor* actor);

/// Resets the weapon's "On"/"Off" animation state based on whether it is currently held.
void resetWeaponOnOffASByHeldStateMaybe(WeaponOnOffAS* state);

/// Spawns the shockwaves for a weapon that is equipped in a matching slot.
void spawnWeaponShockwaves(ksys::act::BaseProcHandle* handle, Weapon* weapon);

/// Spawns the electric water ball for a weapon with chemical energy.
void weaponSpawnElectricWaterBall(ksys::act::BaseProcHandle* handle, Weapon* weapon);
}  // namespace uking::act
