#pragma once

#include "Game/Actor/Action/actionBasicSignalEnemyNotice.h"
#include "Game/Actor/Action/actionMessageSenderBossAwake.h"
#include "Game/Actor/Action/actionMessageSenderBossSleep.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// Wakes up or puts to sleep the actors linked to a boss when the boss emits or stops emitting the
/// basic signal.
class BasicSignalBossAwakeSleep : public BasicSignalEnemyNotice {
    SEAD_RTTI_OVERRIDE(BasicSignalBossAwakeSleep, BasicSignalEnemyNotice)
public:
    explicit BasicSignalBossAwakeSleep(const InitArg& arg);
    ~BasicSignalBossAwakeSleep() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void onBasicSigOn() override;
    void onBasicSigOff() override;

private:
    void wakeUpLinkedActors();
    inline bool isAnyLinkedActorInStateCalc();
    inline bool isAnyLinkedActorNotInStateCalc();

    // 0x20
    MessageSenderBossSleep mSleepSender;
    // 0x38
    MessageSenderBossAwake mAwakeSender;
    // 0x50
    s32 mCountdown = 0;
    // 0x54
    bool mBasicSigOnPending = false;
};
KSYS_CHECK_SIZE_NX150(BasicSignalBossAwakeSleep, 0x58);

}  // namespace uking::action
