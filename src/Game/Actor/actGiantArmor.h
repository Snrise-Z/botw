#pragma once

#include <prim/seadBitFlag.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

class GiantArmor;

/// Computes the damage rate of a GiantArmor on behalf of the actor that owns it. It is queried by
/// GiantArmor::getDamageRate() when set.
class GiantArmorDamageRateProvider {
    SEAD_RTTI_BASE(GiantArmorDamageRateProvider)
public:
    virtual ~GiantArmorDamageRateProvider() = default;

    virtual void getDamageRate(f32* out_scale, s32* out_type, const u32* info) = 0;
};

/// Chemical state of a GiantArmor. updateGiantArmorChemicalFlags() reads and updates it.
struct GiantArmorChemicalState {
    /* 0x00 */ GiantArmor* mActor;
    /* 0x08 */ sead::BitFlag16 mFlags;
    /* 0x10 */ GiantArmorDamageRateProvider* mDamageRateProvider;
};
KSYS_CHECK_SIZE_NX150(GiantArmorChemicalState, 0x18);

/// One of the armour pieces that a Giant can wear; hitting one of its slots damages the Giant.
class GiantArmor : public DynamicActor {
    SEAD_RTTI_OVERRIDE(GiantArmor, DynamicActor)
public:
    explicit GiantArmor(const CreateArg& arg);
    ~GiantArmor() override;

    static GiantArmor* construct(const CreateArg& arg, sead::Heap* heap);

    void onEnterCalcInit() override;
    void preCalcBegin() override;
    void preCalc() override;
    void postCalc() override;
    void postSensorCalc() override;

    bool canWakeUp_() override;
    ksys::act::Actor* m31() override;
    bool shouldUnload(u32* out_reason) override;

    /// Writes the armour's damage scale to @a out_scale and the reaction type to use for it to
    /// @a out_type. @a info is the attack information supplied by the damage callback.
    void getDamageRate(f32* out_scale, s32* out_type, const u32* info);

    /// Links the armour to @a owner and records which of the owner's slots it fills.
    bool setOwnerLink(ksys::act::BaseProc* owner, s32 slot);

    /// Recomputes the chemical flags if @a proc is one of the actors linked to this armour.
    void updateChemicalFlagsIfLinkedActorMaybe(ksys::act::BaseProc* proc);

private:
    /// Serialises writes to the owner links.
    /* 0xb90 */ sead::CriticalSection mOwnerLinkLock;
    /// The owner link is staged here by setOwnerLink() and made active in preCalcBegin().
    /* 0xbd0 */ ksys::act::BaseProcLink mOwnerLinkStaging;
    /* 0xbe0 */ s32 mOwnerSlotStaging = -1;
    /// The active owner link, promoted from the staging link in preCalcBegin().
    /* 0xbe8 */ ksys::act::BaseProcLink mOwnerLink;
    /* 0xbf8 */ s32 mOwnerSlot = -1;
    /* 0xc00 */ GiantArmorChemicalState mChemicalState;
    /// Set when the chemical flags have to be recomputed in the next preCalcBegin().
    /* 0xc18 */ u8 mChemicalFlagsDirty = 0;
};
KSYS_CHECK_SIZE_NX150(GiantArmor, 0xc20);

/// Updates @a state's chemical flags depending on whether @a attacker has hit one of the armour's
/// slots. @a attacker may be null.
void updateGiantArmorChemicalFlags(GiantArmorChemicalState* state, ksys::act::BaseProc* attacker);

}  // namespace uking::act
