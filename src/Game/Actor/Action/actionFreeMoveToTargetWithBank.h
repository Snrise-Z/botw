#pragma once

#include "Game/Actor/Action/actionFreeMoveToTarget.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class FreeMoveToTargetWithBank : public FreeMoveToTarget {
    SEAD_RTTI_OVERRIDE(FreeMoveToTargetWithBank, FreeMoveToTarget)
public:
    explicit FreeMoveToTargetWithBank(const InitArg& arg);
    ~FreeMoveToTargetWithBank() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void calcMove(ksys::phys::CharacterController* cc) override;

    // static_param at offset 0xd0
    const float* mBankAngleMax_s{};
    // static_param at offset 0xd8
    const float* mLimitMoveAngle4Bank_s{};
    /* 0xe0 */ ksys::VFRValue mBankAngle;
    /* 0xec */ f32 mLastBankAngle{};
};
KSYS_CHECK_SIZE_NX150(FreeMoveToTargetWithBank, 0xf0);

}  // namespace uking::action
