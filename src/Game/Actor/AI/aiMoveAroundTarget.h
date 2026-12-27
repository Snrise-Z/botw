#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class MoveAroundTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MoveAroundTarget, ksys::act::ai::Ai)
public:
    explicit MoveAroundTarget(const InitArg& arg);
    ~MoveAroundTarget() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void changeToCirclingMoveChild();
    sead::Vector3f calcNextCirclingTargetPos();
    sead::Vector3f calcCirclingPos(f32 angle, const sead::Vector3f& pos,
                                   const sead::Vector3f& target);
    void resetTurnTime();

    // static_param at offset 0x38
    const int* mTurnTimeBase_s{};
    // static_param at offset 0x40
    const int* mTurnTimeRand_s{};
    // static_param at offset 0x48
    const float* mStartRange_s{};
    // static_param at offset 0x50
    const float* mEndRange_s{};
    // static_param at offset 0x58
    const float* mChangeRangeRate_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};

    /* 0x68 */ ksys::Timer mKeepTargetTimer;
    /* 0x74 */ sead::Vector3f mCachedTargetPos;
    /* 0x80 */ ksys::Timer mRange;
    /* 0x8c */ f32 mTurnTime{};
    /* 0x90 */ s32 mMinTurnTime{};
    /* 0x94 */ s32 mMaxTurnTime{};
};
KSYS_CHECK_SIZE_NX150(MoveAroundTarget, 0x98);

}  // namespace uking::ai
