#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace uking::action {

class OpenMessageDialogBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(OpenMessageDialogBase, ksys::act::ai::Action)
public:
    explicit OpenMessageDialogBase(const InitArg& arg);
    ~OpenMessageDialogBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual const char* getASName();
    virtual void playTalkAS(const sead::SafeString& name);

    // dynamic_param at offset 0x20
    int* mCloseDialogOption_d{};
    // dynamic_param at offset 0x28
    int* mMessageOpenDelayTime_d{};
    // dynamic_param at offset 0x30
    bool* mIsCloseMessageDialog_d{};
    // dynamic_param at offset 0x38
    bool* mIsBecomingSpeaker_d{};
    // dynamic_param at offset 0x40
    bool* mIsOverWriteLabelActorName_d{};
    // dynamic_param at offset 0x48
    bool* mIsWaitAS_d{};
    // dynamic_param at offset 0x50
    sead::SafeString mMessageId_d{};

    // Internal state used while the message dialog is shown.
    f32 _60 = 0.0f;                     // 0x60
    ksys::act::CCAccessor mCCAccessor;  // 0x64
    u32 _6c = 0;                        // 0x6c
    bool _70 = false;                   // 0x70
    bool _71 = false;                   // 0x71
    bool _72 = false;                   // 0x72
    bool _73 = false;                   // 0x73
    bool _74 = false;                   // 0x74
};

}  // namespace uking::action
