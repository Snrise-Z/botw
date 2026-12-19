#pragma once

#include "Game/Actor/AI/aiSleepNormal.h"
#include "Game/Actor/System/actMessageReceiverEnemyNotice.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class MiniGolemSleep : public SleepNormal {
    SEAD_RTTI_OVERRIDE(MiniGolemSleep, SleepNormal)
public:
    explicit MiniGolemSleep(const InitArg& arg);
    ~MiniGolemSleep() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool shouldWakeUp() override;

    // aitree_variable at offset 0x60
    void* mGolemChemicalController_a{};
    // 0x68
    uking::act::MessageReceiverEnemyNotice mNoticeReceiver;
    // 0xd8 (only zero-initialised by the constructor; not read by decompiled code)
    s32 mSleepState{};
};
KSYS_CHECK_SIZE_NX150(MiniGolemSleep, 0xe0);

}  // namespace uking::ai
