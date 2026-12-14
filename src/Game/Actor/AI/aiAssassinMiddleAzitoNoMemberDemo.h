#pragma once

#include "Game/Actor/System/actMessageReceiverEnemyNotice.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinMiddleAzitoNoMemberDemo : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AssassinMiddleAzitoNoMemberDemo, ksys::act::ai::Ai)
public:
    explicit AssassinMiddleAzitoNoMemberDemo(const InitArg& arg);
    ~AssassinMiddleAzitoNoMemberDemo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    /// Switches to the "気づき" (notice) child and arms the enemy target.
    void changeToNoticeChild();

    // static_param at offset 0x38
    const int* mDelayTimeMin_s{};
    // static_param at offset 0x40
    const int* mDelayTimeMax_s{};
    // 0x48
    uking::act::MessageReceiverEnemyNotice mReceiver;
    // No decompiled function reads these two fields: the constructor only zero-initialises the
    // first, and the second is never touched. They are kept under the `_<offset>` convention
    // until a function gives them a meaning.
    // 0xb8
    s32 _b8{};
    // 0xbc
    u32 _bc;
    // 0xc0
    f32 mTimer{};
    // 0xc4
    s32 mDelayTimeMin{};
    // 0xc8
    s32 mDelayTimeMax{};
    // 0xcc
    bool mIsWaiting{};
    // 0xd0
    f32 mNoticeTime{};
};
KSYS_CHECK_SIZE_NX150(AssassinMiddleAzitoNoMemberDemo, 0xd8);

}  // namespace uking::ai
