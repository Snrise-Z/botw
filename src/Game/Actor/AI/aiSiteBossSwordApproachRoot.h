#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SiteBossSwordApproachRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SiteBossSwordApproachRoot, ksys::act::ai::Ai)
public:
    explicit SiteBossSwordApproachRoot(const InitArg& arg);
    ~SiteBossSwordApproachRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Writes the position the move action is aimed at to @a pos.
    virtual void getTargetPos(sead::Vector3f* pos) const;
    /// Recomputes the after image positions and the move destination. Returns whether the
    /// destination is valid.
    virtual bool updateMoveDstPos();
    virtual void changeToMoveStart();
    virtual void changeToMove();
    virtual void changeToSlowMove();
    /// Returns whether the move action may be started.
    virtual bool shouldStartMove();

    // static_param at offset 0x38
    const float* mKeepDistance_s{};
    // static_param at offset 0x40
    const float* mMoveWidth_s{};
    // static_param at offset 0x48
    const float* mBaseOffsetY_s{};
    // static_param at offset 0x50
    const float* mPredictMoveFrame_s{};
    // static_param at offset 0x58
    const bool* mIsCloseMove_s{};
    // static_param at offset 0x60
    const bool* mIsPlayRunStartAS_s{};
    // dynamic_param at offset 0x68
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mOldTargetPos_d{};

    // 0x78
    f32 mCurrentFrame{};
    // 0x7c
    f32 _7c{};
    // 0x80
    f32 _80{};
    // 0x84
    f32 _84{};
    // 0x88
    f32 _88{};
    // 0x8c
    bool _8c{};
    /// Positions used by the after image effect. The move action receives the first three as
    /// "AfterImage0Pos", "AfterImage1Pos" and "MoveDstPos".
    // 0x90
    sead::Vector3f mAfterImagePos[4];
};
KSYS_CHECK_SIZE_NX150(SiteBossSwordApproachRoot, 0xc0);

}  // namespace uking::ai
