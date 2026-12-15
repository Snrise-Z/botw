#pragma once

#include "Game/Actor/AI/aiMessageReceiverHorseRideChargeFail.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class HorseRideChargeAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseRideChargeAttack, ksys::act::ai::Ai)
public:
    explicit HorseRideChargeAttack(const InitArg& arg);
    ~HorseRideChargeAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    /// Changes the current child to the "command" child.
    void changeToCommandChild();
    // static_param at offset 0x38
    const int* mUpperBodyASSlot_s{};
    // static_param at offset 0x40
    const int* mLowerBodyASSlot_s{};
    // static_param at offset 0x48
    const int* mWeaponIdx_s{};
    // static_param at offset 0x50
    const float* mAttackableAngle_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};

    /* 0x60 */ MessageReceiverHorseRideChargeFail mReceiver;
    /// Whether the rider, its weapon or its horse currently has attack information.
    /* 0x98 */ bool mHasAttackInfo{};
    /* 0x9c */ ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(HorseRideChargeAttack, 0xa8);

}  // namespace uking::ai
