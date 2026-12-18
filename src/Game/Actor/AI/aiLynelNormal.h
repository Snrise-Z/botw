#pragma once

#include "Game/Actor/AI/aiLandHumEnemyNormal.h"
#include "Game/Actor/AI/aiMessageReceiverAlarmLynel.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LynelNormal : public LandHumEnemyNormal {
    SEAD_RTTI_OVERRIDE(LynelNormal, LandHumEnemyNormal)
public:
    explicit LynelNormal(const InitArg& arg);
    ~LynelNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    void changeToWait() override;
    void getNoticeResponse(NextState& out, s32 notice_type) override;
    bool findNoticeTarget(TargetInfo* target, NextState& next) override;
    void setNoticeTarget(s32 notice_type, TargetInfo* target) override;
    void getNextStateOnChildEnd(NextState& out) override;
    bool overrideNextState(NextState& next) override;

protected:
    /// Flag bit of the "LynelAIFlags" AI tree variable; while the alarm is active the Lynel
    /// keeps its target even when it is beyond the lost distance.
    static constexpr s32 cFlagKeepTarget = 0x10;

    // aitree_variable at offset 0x400
    int* mLynelAreaAlarmPoint_a{};
    // aitree_variable at offset 0x408
    int* mLynelAIFlags_a{};
    // aitree_variable at offset 0x410
    int* mLynelNoticeAttackRepeatNum_a{};
    /// Receives the alarm message sent by MessageSenderAlarmLynel.
    /* 0x418 */ MessageReceiverAlarmLynel mAlarmReceiver;
    /// Only zero-initialised; no decompiled function accesses it.
    /* 0x450 */ u32 _450{};
    /// Only initialised by the constructor; no decompiled function accesses it.
    /* 0x454 */ u32 _454;
    /// Highest alarm point received since the last calc_().
    /* 0x458 */ s32 mAlarmPoint{};
    /// Set when an alarm message is received; cleared by calc_().
    /* 0x45c */ bool mAlarmReceived{};
};
KSYS_CHECK_SIZE_NX150(LynelNormal, 0x460);

}  // namespace uking::ai
