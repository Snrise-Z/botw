#pragma once

#include "Game/Actor/AI/aiGiantArmorRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ChemicalGiantArmorRoot : public GiantArmorRoot {
    SEAD_RTTI_OVERRIDE(ChemicalGiantArmorRoot, GiantArmorRoot)
public:
    explicit ChemicalGiantArmorRoot(const InitArg& arg);
    ~ChemicalGiantArmorRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Drains the energy of the actor's chemical element at the rate configured by ElectricTime.
    void updateElectricDischarge();

    // static_param at offset 0x38
    const int* mElectricTime_s{};
    // static_param at offset 0x40
    const float* mElectricDamageScale_s{};
    /// Set while the electric discharge is running, i.e. while the chemical energy is still
    /// being drained.
    bool mIsElectricDischargeActive{};  // 0x48
    /// Highest energy the chemical element had since the discharge started; the discharge rate
    /// in updateElectricDischarge is derived from it.
    f32 mElectricDischargeEnergy{};  // 0x4c
};

}  // namespace uking::ai
