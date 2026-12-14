#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseKickBackAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(HorseKickBackAction, ksys::act::ai::Action)
public:
    explicit HorseKickBackAction(const InitArg& arg);
    ~HorseKickBackAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    enum class Flag : u8 {
        /// Set on enter and cleared once the gear decision has been made.
        GearChangePending = 1,
        /// Set when the success animation state machine was requested successfully.
        ASRequestSucceeded = 2,
    };

    // static_param at offset 0x20
    const int* mSucceedGear_s{};
    // static_param at offset 0x28
    sead::SafeString mASName_s{};
    // 0x38
    sead::TypedBitFlag<Flag> mFlags{};
};
KSYS_CHECK_SIZE_NX150(HorseKickBackAction, 0x40);

}  // namespace uking::action
