#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NPCRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCRoot, ksys::act::ai::Ai)
public:
    explicit NPCRoot(const InitArg& arg);
    ~NPCRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void onPreDelete() override;
    bool hasPreDeleteCb() override;

    /// Switches the NPC back to its default "Timeline" state.
    /// The body (0x71004dcbb0) has not been decompiled yet; only its signature is known.
    virtual void changeToDefaultState();
    /// Clears the state that was set when the NPC was last attacked.
    /// The body (0x71004d9608) has not been decompiled yet; only its signature is known.
    void resetAttackedState();

protected:
    // static_param at offset 0x38
    const int* mReleaseInterest2Time_s{};
    // static_param at offset 0x40
    const float* mPlayerHitVelocity_s{};
    // static_param at offset 0x48
    sead::SafeString mStaggerUpperASName_s{};
    // static_param at offset 0x58
    sead::SafeString mStaggerUpperRunASName_s{};
    // The remaining NPCRoot members are not decompiled yet. This region only keeps the layout of
    // derived classes correct.
    u8 _68[0x1d0];
};
KSYS_CHECK_SIZE_NX150(NPCRoot, 0x238);

}  // namespace uking::ai
