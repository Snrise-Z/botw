#pragma once

#include <thread/seadCriticalSection.h>
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actGiantArmorChemicalState.h"
#include "Game/Actor/actGiantArmorDamageRateProvider.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// One of the armour pieces that a Giant can wear; hitting one of its slots damages the Giant.
class GiantArmor : public DynamicActor {
    SEAD_RTTI_OVERRIDE(GiantArmor, DynamicActor)
public:
    explicit GiantArmor(const CreateArg& arg);
    ~GiantArmor() override;

    static GiantArmor* construct(const CreateArg& arg, sead::Heap* heap);

    void onEnterCalcInit() override;
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    void preCalc() override;
    void postCalc() override;
    void postSensorCalc() override;

    bool canWakeUp_() override;
    ksys::act::Actor* getAttachedActor() override;
    bool shouldUnload(u32* out_reason) override;

    /// Writes the armour's damage scale to @a out_scale and the reaction type to use for the
    /// attack to @a out_type. @a info is the attack information supplied by the damage callback.
    void getDamageRate(f32* out_scale, s32* out_type, const u32* info);

    /// Links the armour to @a owner and records which of the owner's slots it fills.
    bool setOwnerLink(ksys::act::BaseProc* owner, s32 slot);

    /// Recomputes the chemical flags if @a proc is one of the actors linked to this armour.
    void updateChemicalFlagsIfLinkedActorMaybe(ksys::act::BaseProc* proc);

    /// Returns the link to the actor that owns this armour piece.
    ksys::act::BaseProcLink& getOwnerLink() { return mOwnerLink; }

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

}  // namespace uking::act
