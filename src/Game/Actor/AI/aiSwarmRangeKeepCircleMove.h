#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwarmRangeKeepCircleMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SwarmRangeKeepCircleMove, ksys::act::ai::Ai)
public:
    explicit SwarmRangeKeepCircleMove(const InitArg& arg);
    ~SwarmRangeKeepCircleMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;
    bool isFailed() const override;

private:
    inline void resetCircleAngle();
    inline void advanceCircleAngle();
    void updateCirclePos();
    inline void changeToMove();

    // static_param at offset 0x38
    const float* mBaseDist_s{};
    // static_param at offset 0x40
    const float* mOutDist_s{};
    // static_param at offset 0x48
    const float* mSpeed_s{};
    // static_param at offset 0x50
    const float* mUpdateCircleMoveDistance_s{};

    f32 mCircleAngle{};
    s32 mCircleDirection = 1;
    sead::Vector3f mCirclePos;
};
KSYS_CHECK_SIZE_NX150(SwarmRangeKeepCircleMove, 0x70);

}  // namespace uking::ai
