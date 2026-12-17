#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class FireBurnBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FireBurnBase, ksys::act::ai::Action)
public:
    explicit FireBurnBase(const InitArg& arg);
    ~FireBurnBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Sets whether the actor is burning, updating the attention client and the basic signal.
    virtual void setBurning(bool burning);

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // static_param at offset 0x20
    const bool* mChemicalRigidOn_s{};
    // map_unit_param at offset 0x28
    const bool* mInitBurnState_m{};
    // 0x30
    bool mIsBurning{};
};

}  // namespace uking::action
