#pragma once

#include "Game/Actor/AI/aiGuardianMiniMessageSender.h"
#include "Game/Actor/AI/aiMessageReceiverBlowOffSpin.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys {
class Message;
}

namespace uking::ai {

class GuardianMiniBlownOff : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GuardianMiniBlownOff, ksys::act::ai::Ai)
public:
    explicit GuardianMiniBlownOff(const InitArg& arg);
    ~GuardianMiniBlownOff() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override {}
    bool handleMessage_(const ksys::Message& message) override;

    /// Tells the actor that it has been blown off, using the blow off direction computed from the
    /// damage direction the actor last received.
    void notifyAreaOfBlowOffDir(f32 rotNeckSpeedScale);

    // static_param at offset 0x38
    const float* mRotNeckAngle_s{};
    // static_param at offset 0x40
    const float* mRotNeckSpeed_s{};
    // 0x48
    GuardianMiniMessageSender* mSender{};
    // 0x50
    MessageReceiverBlowOffSpin mReceiver;
};
KSYS_CHECK_SIZE_NX150(GuardianMiniBlownOff, 0xa0);

}  // namespace uking::ai
