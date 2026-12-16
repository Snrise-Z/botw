#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "aal/Handle.h"

namespace aal {
class AssetInfo;
class Emitter;
}  // namespace aal

namespace uking::action {

class DemoVoiceTrigger : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DemoVoiceTrigger, ksys::act::ai::Action)
public:
    explicit DemoVoiceTrigger(const InitArg& arg);
    ~DemoVoiceTrigger() override;

    void allocVoiceEmitter(sead::Heap* heap);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// Builds the voice file path that the current language uses. The formatted path is written
    /// to @a out; the buffer is stored in mPath.
    class VoiceFilePath {
    public:
        virtual bool makeDemoVoiceFilePath(sead::SafeString* out, const aal::AssetInfo& info);

        /* 0x08 */ sead::FixedSafeString<128> mPath;
    };

    void playVoiceAndOpenMessage(const sead::SafeString& label, bool hide_caption);

    // dynamic_param at offset 0x20
    bool* mIsHideCaption_d{};
    // dynamic_param at offset 0x28
    sead::SafeString mLabel_d{};
    // dynamic_param at offset 0x38
    sead::SafeString mActorInstance_d{};
    /* 0x48 */ aal::Emitter* mVoiceEmitter = nullptr;
    /* 0x50 */ bool mPageBreak = false;
    /* 0x51 */ bool mIsFlowchartEvent = false;
    /* 0x52 */ bool mIsHideCaption = false;
    /* 0x58 */ VoiceFilePath mVoiceFilePath;
    /* 0xf8 */ aal::Handle mVoiceHandle;
};
KSYS_CHECK_SIZE_NX150(DemoVoiceTrigger, 0x108);

}  // namespace uking::action
