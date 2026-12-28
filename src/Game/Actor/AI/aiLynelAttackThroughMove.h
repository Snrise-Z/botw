#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LynelAttackThroughMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LynelAttackThroughMove, ksys::act::ai::Ai)
public:
    explicit LynelAttackThroughMove(const InitArg& arg);
    ~LynelAttackThroughMove() override;

    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mSideOffsetDirType_s{};
    // static_param at offset 0x40
    const int* mCliffFailTime_s{};
    // static_param at offset 0x48
    const int* mWeaponIdx_s{};
    // static_param at offset 0x50
    const float* mSideOffset_s{};
    // static_param at offset 0x58
    const float* mThroughDist_s{};
    // static_param at offset 0x60
    const float* mAcceptableRadius_s{};
    // static_param at offset 0x68
    const float* mFrontAngle_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};

    /* 0x78 */ sead::Vector3f mStartPos;
    /* 0x84 */ sead::Vector3f mThroughMoveDestPos;
    /* 0x90 */ f32 mCliffFailTimer{};
    /* 0x94 */ s32 mCliffFailTimeMin{};
    /* 0x98 */ s32 mCliffFailTimeMax{};

private:
    void changeToDrawNearChild();
    void calcThroughMoveDestPos(sead::Vector3f* out);
};
KSYS_CHECK_SIZE_NX150(LynelAttackThroughMove, 0xa0);

}  // namespace uking::ai
