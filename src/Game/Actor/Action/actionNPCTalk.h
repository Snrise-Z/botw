#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {
class NPC;
}

namespace uking::action {

class NPCTalk : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCTalk, ksys::act::ai::Action)
public:
    explicit NPCTalk(const InitArg& arg);
    ~NPCTalk() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mIsRemainOpeningDialog_s{};
    // static_param at offset 0x28
    const int* mMinTalkTime_s{};
    // dynamic_param at offset 0x30
    bool* mIsCloseMessageDialog_d{};
    // dynamic_param at offset 0x38
    bool* mIsBecomingSpeaker_d{};
    // dynamic_param at offset 0x40
    bool* mIsOverWriteLabelActorName_d{};
    // dynamic_param at offset 0x48
    sead::SafeString mMessageId_d{};
    // dynamic_param at offset 0x58
    sead::SafeString mASName_d{};

private:
    /* 0x68 */ bool mDialogOpened = false;
    /* 0x69 */ bool mIsSpeaking = false;
    /* 0x6a */ bool mWaitingForSpeech = false;
    /* 0x6b */ bool mWaitingForCurrentAS = false;
    /* 0x6c */ bool mWaitingForMoveEnd = false;
    /* 0x6d */ bool mWaitingForPreviousDialog = false;
    /* 0x6e */ bool mClosingDialog = false;
    /* 0x6f */ bool mFaceASFromEvent = false;
    /* 0x70 */ s32 mDialogMode = 0;
    /* 0x78 */ sead::SafeString mTalkASName;
    /* 0x88 */ sead::SafeString mTalkFaceASName;
    /* 0x98 */ sead::FixedSafeString<32> mDefaultFaceASName;
    /* 0xd0 */ ksys::Timer mMinTalkTimer;
    /* 0xe0 */ act::NPC* mNPC = nullptr;
};
KSYS_CHECK_SIZE_NX150(NPCTalk, 0xe8);

}  // namespace uking::action
