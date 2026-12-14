#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// View of the object referenced by an EventELink delay-emit parameter's trailing pointer (which
/// the xlink2 header keeps private); the create action only sets the flag word at 0x20.
struct ELinkDelayEmitTarget {
    u8 _0[0x20];
    u32 mFlags;  // 0x20
};

/// View of the trailing part of EventELink's delay-emit parameter (whose members are private in
/// the xlink2 header): the target pointer at 0xf8.
struct EventELinkDelayEmitTail {
    u8 _0[0xf8];
    ELinkDelayEmitTarget* mTarget;  // 0xf8
};

class XLinkEventCreateAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(XLinkEventCreateAction, ksys::act::ai::Action)
public:
    explicit XLinkEventCreateAction(const InitArg& arg);
    ~XLinkEventCreateAction() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    bool oneShot_() override;

    // dynamic_param at offset 0x20
    bool* mIsTargetDemoSLinkUser_d{};
    // dynamic_param at offset 0x28
    sead::SafeString mELinkKey_d{};
    // dynamic_param at offset 0x38
    sead::SafeString mSLinkKey_d{};
};

}  // namespace uking::action
