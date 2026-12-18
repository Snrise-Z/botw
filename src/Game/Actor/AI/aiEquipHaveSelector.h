#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EquipHaveSelector : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EquipHaveSelector, ksys::act::ai::Ai)
public:
    explicit EquipHaveSelector(const InitArg& arg);
    ~EquipHaveSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

    /// Returns whether the actor has no weapon equipped in the configured slot.
    virtual bool hasNoEquipment() const;

protected:
    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    /// Only zero-initialised by the constructor. No code in the binary reads or writes it (all
    /// EquipHaveSelector and HaveNoWeaponSelector functions were inspected), so the value it is
    /// meant to hold is unknown; it is kept to preserve the class layout.
    /* 0x40 */ void* _40{};
};
KSYS_CHECK_SIZE_NX150(EquipHaveSelector, 0x48);

}  // namespace uking::ai
