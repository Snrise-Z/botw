#pragma once

#include "Game/Actor/AI/aiMessageReceiverHorseRideTurnFail.h"
#include "Game/Actor/AI/aiMessageReceiverHorseRideTurnFinish.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseRideTurn : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseRideTurn, ksys::act::ai::Ai)
public:
    explicit HorseRideTurn(const InitArg& arg);
    ~HorseRideTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    // static_param at offset 0x38
    const float* mFinAngle_s{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mTargetPos_d{};

    /* 0x48 */ MessageReceiverHorseRideTurnFinish mFinishReceiver;
    /* 0x80 */ MessageReceiverHorseRideTurnFail mFailReceiver;
};
KSYS_CHECK_SIZE_NX150(HorseRideTurn, 0xb8);

}  // namespace uking::ai
