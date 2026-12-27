#pragma once

#include "Game/Actor/Action/actionFreeMove.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class FreeMoveRandom : public FreeMove {
    SEAD_RTTI_OVERRIDE(FreeMoveRandom, FreeMove)
public:
    explicit FreeMoveRandom(const InitArg& arg);
    ~FreeMoveRandom() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool initMove(ksys::phys::CharacterController* cc) override;
    void calcMove(ksys::phys::CharacterController* cc) override;
    bool isMoveFinished() override;

    // static_param at offset 0xa8
    const float* mRandVertical_s{};
    // static_param at offset 0xb0
    const float* mRandHorizontal_s{};
    // static_param at offset 0xb8
    const float* mRandSpeedMax_s{};
    // static_param at offset 0xc0
    const float* mRandSpeedMin_s{};
    // static_param at offset 0xc8
    const float* mTargetDistance_s{};
    // static_param at offset 0xd0
    const float* mHeightMax_s{};
    // static_param at offset 0xd8
    const float* mHeightMin_s{};
    // static_param at offset 0xe0
    const float* mMoveAreaRadius_s{};

    /* 0xe8 */ sead::Vector3f mInitialDirection;
    /* 0xf4 */ sead::Vector3f mTargetDirection;
    /* 0x100 */ f32 mMoveSpeed{};
    /* 0x104 */ f32 mTurnSpeed{};
    /* 0x108 */ f32 mTargetDistance{};
    /* 0x10c */ ksys::Timer mHeightCheckTimer;
};
KSYS_CHECK_SIZE_NX150(FreeMoveRandom, 0x118);

}  // namespace uking::action
