#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ItemConductorDemoBind : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ItemConductorDemoBind, ksys::act::ai::Action)
public:
    explicit ItemConductorDemoBind(const InitArg& arg);
    ~ItemConductorDemoBind() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    float* mRotOffsetX_d{};
    // dynamic_param at offset 0x28
    float* mRotOffsetY_d{};
    // dynamic_param at offset 0x30
    float* mRotOffsetZ_d{};
    // dynamic_param at offset 0x38
    float* mTransOffsetX_d{};
    // dynamic_param at offset 0x40
    float* mTransOffsetY_d{};
    // dynamic_param at offset 0x48
    float* mTransOffsetZ_d{};
    // dynamic_param at offset 0x50
    sead::SafeString mActorName_d{};
    // dynamic_param at offset 0x60
    sead::SafeString mUniqueName_d{};
    // dynamic_param at offset 0x70
    sead::SafeString mNodeName_d{};

private:
    enum class BindTarget : s8 {
        None = -1,
        EventActor = 0,
        Waist = 1,
        Hand = 2,
    };

    // The most recent binding request, even if the target could not be acquired.
    BindTarget mBindTarget = BindTarget::None;
};
KSYS_CHECK_SIZE_NX150(ItemConductorDemoBind, 0x88);

}  // namespace uking::action
