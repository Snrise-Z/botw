#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actMessageReceiverEnemyNotice.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyWarnNoticeSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyWarnNoticeSelect, ksys::act::ai::Ai)
public:
    explicit EnemyWarnNoticeSelect(const InitArg& arg);
    ~EnemyWarnNoticeSelect() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

    virtual void finishWarn();
    void getWarnTargetPos(sead::Vector3f* pos);

protected:
    bool shouldForceDiscover(s32 notice_level) const;
    bool updateWarnTimer();
    void changeToDiscover(bool force);
    s32 getTargetNoticeLevel();
    void changeToAlertChild();
    void updateWarnTimerAndNoticeUI();

    // static_param at offset 0x38
    const int* mWarnNoticeTime_s{};
    // static_param at offset 0x40
    const int* mWarnNoticeTimeRnd_s{};
    // static_param at offset 0x48
    const int* mWarnBlinkTime_s{};
    // static_param at offset 0x50
    const int* mLostCounter_s{};
    // static_param at offset 0x58
    const int* mPenaltyStair2Num_s{};
    // static_param at offset 0x60
    const float* mMaxCountUp_s{};
    // static_param at offset 0x68
    const float* mPenalty_s{};
    // static_param at offset 0x70
    const int* mNoPenaltyNum_s{};
    // static_param at offset 0x78
    const bool* mIsSight_s{};
    // static_param at offset 0x80
    const bool* mIsWorry_s{};
    // dynamic_param at offset 0x88
    bool* mForceNotice_d{};
    // dynamic_param at offset 0x90
    ksys::act::BaseProcLink* mTargetActor_d{};
    // aitree_variable at offset 0x98
    bool* mIsTrgChangeUnderWaterState_a{};
    // 0xa0
    f32 mLostTimer{};
    // 0xa4
    s32 mLostTimerMin{};
    // 0xa8
    s32 mLostTimerMax{};
    // 0xac
    f32 mBlinkTimer{};
    // 0xb0
    s32 mBlinkTimerMin{};
    // 0xb4
    s32 mBlinkTimerMax{};
    // 0xb8
    uking::act::MessageReceiverEnemyNotice mNoticeReceiver;
    // 0x128 (unused: only zero-initialized)
    u32 _128{};
    // 0x12c (unused: layout only; no decompiled code accesses it)
    u32 _12c;
    // 0x130
    f32 mWarnTimer{};
    // 0x134
    s32 mCounter{};
    // 0x138
    bool mIsWarned{};
    // 0x139
    bool mWasNoticeShown{};
};
KSYS_CHECK_SIZE_NX150(EnemyWarnNoticeSelect, 0x140);

}  // namespace uking::ai
