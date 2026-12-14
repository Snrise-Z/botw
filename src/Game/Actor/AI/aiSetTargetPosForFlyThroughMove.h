#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SetTargetPosForFlyThroughMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SetTargetPosForFlyThroughMove, ksys::act::ai::Ai)
public:
    explicit SetTargetPosForFlyThroughMove(const InitArg& arg);
    ~SetTargetPosForFlyThroughMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;

    /// Computes the position the actor should move through and writes it to @a out.
    void calcFlyThroughPos(sead::Vector3f* out);

    // static_param at offset 0x38
    const float* mTargetPosFixDist_s{};
    // static_param at offset 0x40
    const float* mThroughDist_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    // 0x50: the fly-through position computed by calcFlyThroughPos()
    sead::Vector3f mFlyThroughPos;
};
KSYS_CHECK_SIZE_NX150(SetTargetPosForFlyThroughMove, 0x60);

}  // namespace uking::ai
