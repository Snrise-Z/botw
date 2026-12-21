#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SoundTriggerTag : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SoundTriggerTag, ksys::act::ai::Ai)
public:
    explicit SoundTriggerTag(const InitArg& arg);
    ~SoundTriggerTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Switches to the "再生" (play) child, forwarding the trigger parameters to it.
    void changeToPlayState();

    // map_unit_param at offset 0x38
    const int* mSoundDelay_m{};
    // map_unit_param at offset 0x40
    sead::SafeString mSound_m{};
    // map_unit_param at offset 0x50
    sead::SafeString mSLinkInst_m{};
    // static_param at offset 0x60
    const bool* mAlways_s{};
    // 0x68
    /// Whether the actor's basic signal was on during the last calculation.
    bool mBasicSig{};
};
KSYS_CHECK_SIZE_NX150(SoundTriggerTag, 0x70);

}  // namespace uking::ai
