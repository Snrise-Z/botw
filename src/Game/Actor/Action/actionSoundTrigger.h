#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "xlink2/xlink2HandleSLink.h"

namespace uking::action {

class SoundTrigger : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SoundTrigger, ksys::act::ai::Action)
public:
    explicit SoundTrigger(const InitArg& arg);
    ~SoundTrigger() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Emits the sound event and returns whether it could be emitted.
    bool emitSound();

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mSoundDelay_d{};
    // dynamic_param at offset 0x28
    sead::SafeString mSound_d{};
    // dynamic_param at offset 0x38
    sead::SafeString mSLinkInst_d{};
    // 0x48: frames left until the sound is emitted; -1 once it has been emitted
    s32 mSoundDelay{-1};
    // 0x50: the emitted sound event
    xlink2::HandleSLink mHandle;
    // 0x60: whether the sound has started playing
    bool mIsPlaying{};
};
KSYS_CHECK_SIZE_NX150(SoundTrigger, 0x68);

}  // namespace uking::action
