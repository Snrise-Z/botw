#pragma once

#include "Game/Actor/AI/aiMessageReceiverHorseRideMoveToFail.h"
#include "Game/Actor/AI/aiMessageReceiverHorseRideMoveToFinish.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseRideMoveTo : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseRideMoveTo, ksys::act::ai::Ai)
public:
    explicit HorseRideMoveTo(const InitArg& arg);
    ~HorseRideMoveTo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    // static_param at offset 0x38
    const int* mUpperBodyASSlot_s{};
    // static_param at offset 0x40
    const int* mLowerBodyASSlot_s{};
    // static_param at offset 0x48
    const int* mWeaponIdx_s{};
    // static_param at offset 0x50
    const float* mFinRadius_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};

    /* 0x60 */ MessageReceiverHorseRideMoveToFinish mFinishReceiver;
    /* 0x98 */ MessageReceiverHorseRideMoveToFail mFailReceiver;
};
KSYS_CHECK_SIZE_NX150(HorseRideMoveTo, 0xd0);

}  // namespace uking::ai
