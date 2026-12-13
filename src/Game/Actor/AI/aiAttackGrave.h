#pragma once

#include "Game/Actor/AI/aiMessageReceiverCallCancelMaybe.h"
#include "Game/Actor/AI/aiMessageReceiverDetonateBomb.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AttackGrave : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AttackGrave, ksys::act::ai::Ai)
public:
    explicit AttackGrave(const InitArg& arg);
    ~AttackGrave() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    /* 0x38 */ MessageReceiverDetonateBomb mDetonateBombReceiver;
    /* 0x70 */ MessageReceiverCallCancelMaybe mCallCancelReceiver;
    // Not read by any decompiled function; only default-initialised.
    /* 0xb8 */ u32 _b8 = 0;
};
KSYS_CHECK_SIZE_NX150(AttackGrave, 0xc0);

}  // namespace uking::ai
