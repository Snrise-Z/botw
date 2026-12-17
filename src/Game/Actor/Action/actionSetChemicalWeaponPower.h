#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SetChemicalWeaponPower : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SetChemicalWeaponPower, ksys::act::ai::Action)
public:
    explicit SetChemicalWeaponPower(const InitArg& arg);
    ~SetChemicalWeaponPower() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void updateChargeASForPower(float power);

    /// Sets the chemical power driving the weapon's XLink effects.
    void setChemicalPowerEffect(f32 power, bool event_on);

    /// Emits the looping "ChemSwordChargeLoop" XLink event on the weapon if @a event_on is set;
    /// nothing is emitted when it is cleared.
    void emitChargeLoopEvent(bool event_on);

protected:
    void calc_() override;

    // 0x1c: -1 before the charge AS has been selected, 0 while charging, 1 when fully charged.
    s32 mChargeState = -1;
};
KSYS_CHECK_SIZE_NX150(SetChemicalWeaponPower, 0x20);

}  // namespace uking::action
