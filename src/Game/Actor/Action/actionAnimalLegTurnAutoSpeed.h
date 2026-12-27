#pragma once

#include "Game/Actor/Action/actionForkAnimalASPlay.h"
#include "Game/Actor/actAnimalLegTurn.h"

namespace uking::action {

class AnimalLegTurnAutoSpeed : public ForkAnimalASPlay {
    SEAD_RTTI_OVERRIDE(AnimalLegTurnAutoSpeed, ForkAnimalASPlay)
public:
    explicit AnimalLegTurnAutoSpeed(const InitArg& arg);
    ~AnimalLegTurnAutoSpeed() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    /* 0x068 */ f32 mRotAccRatio{};
    /* 0x06c */ f32 mRotRatio{};
    /* 0x070 */ f32 mTargetSpeed{};
    /* 0x078 */ act::AnimalLegTurn mLegTurn;
    /* 0x190 */ sead::Matrix33f mRotation;
    /* 0x1b4 */ bool mUsePivot{};
    /* 0x1b8 */ sead::Vector3f mTargetPos{0.0f, 0.0f, 0.0f};
    /* 0x1c4 */ f32 mTurnSpeed{};
};
KSYS_CHECK_SIZE_NX150(AnimalLegTurnAutoSpeed, 0x1c8);

}  // namespace uking::action
