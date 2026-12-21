#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayASForDemo : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PlayASForDemo, ksys::act::ai::Action)
public:
    explicit PlayASForDemo(const InitArg& arg);
    ~PlayASForDemo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns the frame of the animation on slot 0 of the AS list.
    virtual f32 getSyncFrame() const;
    /// Whether the action should synchronise the animation frame to the AS list's timeline.
    virtual bool shouldSyncFrame() const;

    /// Returns the sequence set index for the demo AS, or 0 if none was set.
    s32 getTargetIndex() const;
    /// Returns the sequence index for the demo AS, or 0 if no target index was set.
    s32 getSeqBank() const;

    // static_param at offset 0x20
    const int* mAnimeDrivenSettings_s{};
    // dynamic_param at offset 0x28
    int* mTargetIndex_d{};
    // dynamic_param at offset 0x30
    int* mSeqBank_d{};
    // dynamic_param at offset 0x38
    int* mIsEnabledAnimeDriven_d{};
    // dynamic_param at offset 0x40
    int* mClothWarpMode_d{};
    // dynamic_param at offset 0x48
    float* mMorphingFrame_d{};
    // dynamic_param at offset 0x50
    bool* mIsIgnoreSame_d{};
    // dynamic_param at offset 0x58
    sead::SafeString mASName_d{};
    // 0x68: fields that have not been decompiled yet (a CCAccessor and the animation-driven
    // motion state live here).
    u8 _68[0x48];  // 0x68
};
KSYS_CHECK_SIZE_NX150(PlayASForDemo, 0xb0);

}  // namespace uking::action
