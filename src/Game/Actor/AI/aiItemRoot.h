#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ItemRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ItemRoot, ksys::act::ai::Ai)
public:
    explicit ItemRoot(const InitArg& arg);
    ~ItemRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Switches the item to its initial state (the "normal" child AI).
    virtual void changeToInitialState();
    /// Switches the item to the "normal" child AI.
    virtual void changeToNormal();

protected:
    // static_param at offset 0x38
    const float* mAtHitImpulseRate_s{};
    // map_unit_param at offset 0x40
    const int* mInitMotionStatus_m{};
    // Whether the item was hit this frame (grabbed with Magnesis, hit by a sensor attack or
    // showing its basic signal).
    // 0x48
    bool mIsHit{};
};
KSYS_CHECK_SIZE_NX150(ItemRoot, 0x50);

}  // namespace uking::ai
