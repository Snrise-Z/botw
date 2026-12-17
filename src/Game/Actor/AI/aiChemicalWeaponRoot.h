#pragma once

#include "Game/Actor/AI/aiWeaponRootAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ChemicalWeaponRoot : public WeaponRootAI {
    SEAD_RTTI_OVERRIDE(ChemicalWeaponRoot, WeaponRootAI)
public:
    explicit ChemicalWeaponRoot(const InitArg& arg);
    ~ChemicalWeaponRoot() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
    friend void updateWeaponChemicalEnergyAS(ChemicalWeaponRoot* ai);

    /// Fields in [0xa8, 0xe8) have not been decompiled yet.
    u8 _a8[0x40];
    /// Whether the chemical offensive effect is currently enabled.
    /* 0xe8 */ bool mIsChemicalOffensive{};
    /// The state of the chemical charge animation: -1 before the charge animation was selected,
    /// 0 while charging, 1 when fully charged and 2 once the offensive reset was applied.
    /* 0xec */ s32 mChemicalASState{-1};
};

}  // namespace uking::ai
