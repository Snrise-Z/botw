#pragma once

#include "Game/Actor/actMessage3DText.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class NpcTebaRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NpcTebaRoot, ksys::act::ai::Ai)
public:
    explicit NpcTebaRoot(const InitArg& arg);
    ~NpcTebaRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mShowMessageLockonMinInterval_s{};
    // static_param at offset 0x40
    const float* mApproachPlayerHeight_s{};
    // static_param at offset 0x48
    const float* mShowMessageDoDist_s{};

private:
    /* 0x50 */ bool mLockOnMessagePending = false;
    /* 0x51 */ bool mPlayerInMessageRange = false;
    /* 0x54 */ ksys::Timer mRideEnableDelay;
    /* 0x60 */ ksys::Timer mLockOnMessageCooldown;
    /* 0x70 */ act::Message3DText mMessage;
};
KSYS_CHECK_SIZE_NX150(NpcTebaRoot, 0x148);

}  // namespace uking::ai
