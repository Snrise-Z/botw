#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "Game/Actor/actWeaponChemicalEnergy.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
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

    /// @return the attack power of the weapon when it is used by @a actor, including the
    /// attack power bonuses granted by the weapon's modifiers.
    /// The body (0x71002e88d8) has not been decompiled yet; only its signature is known.
    s32 getEffectiveAttackPower(ksys::act::Actor* actor);

    /// Fields in [0xab8, 0xcf0) have not been decompiled yet.
    u8 _ab8[0x238];
    /// The kind of weapon (see EquipDisplayCreate::calc_); -1 if unknown.
    /* 0xcf0 */ s32 mWeaponType = -1;
    /// Fields in [0xcf4, 0xd38) have not been decompiled yet.
    u8 _cf4[0x44];
    /// The chemical energy of the weapon, if it has any; created in prepareInit_.
    /* 0xd38 */ WeaponChemicalEnergy* mChemicalEnergy = nullptr;
    /// Fields in [0xd40, 0xd68) have not been decompiled yet.
    u8 _d40[0x28];

    /// The attack rigid body that the weapon is currently using.
    /* 0xd68 */ ksys::phys::RigidBody* mAtkBody = nullptr;
    /// Candidate attack rigid body used when the weapon is held by the player.
    /* 0xd70 */ ksys::phys::RigidBody* mAtkPlayerBody = nullptr;
    /// Candidate attack rigid body used when the weapon is held by an enemy.
    /* 0xd78 */ ksys::phys::RigidBody* mAtkEnemyBody = nullptr;
    /// Candidate attack rigid body used when the weapon is held by an NPC.
    /* 0xd80 */ ksys::phys::RigidBody* mAtkNPCBody = nullptr;
    /// Fields in [0xd88, 0x1038) have not been decompiled yet.
    u8 _d88[0x2b0];
};
KSYS_CHECK_SIZE_NX150(Weapon, 0x1038);

}  // namespace uking::act
