#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Map/mapRailMover.h"

namespace uking::ai {

class GolfBallRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GolfBallRoot, ksys::act::ai::Ai)
public:
    explicit GolfBallRoot(const InitArg& arg);
    ~GolfBallRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void setupSmashCamera();

    // static_param at offset 0x38
    const int* mIntSmashJudgeFrame_s{};
    // static_param at offset 0x40
    const int* mIntSmashContinueFrame_s{};
    // static_param at offset 0x48
    const float* mFloatJudgeSmash_s{};
    // static_param at offset 0x50
    const float* mFloatJudgeStop_s{};
    // 0x58: position used when retrying the shot
    sead::Vector3f mRetryPos{};
    // 0x64
    bool mSmashRequested{};
    bool mSmashJudgeSuccess{};
    // 0x68
    s32 mSmashJudgeFrameCounter{};
    // 0x6c
    bool mIsSmashCameraActive{};
    // 0x70
    s32 mSmashContinueFrameCounter{};
    // 0x74: position of the FldObj_FlagChallengeGoal_A goal object
    sead::Vector3f mGoalPos{};
    // 0x80
    ksys::map::RailMover mRailMover;
    // 0xe0
    bool mIsMovingToRetryPos{};
    // 0xe4
    f32 mSmashCameraSideSign{1.0f};
    // 0xe8
    sead::Vector3f mSmashCameraPos2{};
    // 0xf4
    sead::Vector3f mSmashCamera2LookOffset{};
    // 0x100
    sead::Vector3f mSmashCamera2LookOffsetDelta{};
    // 0x10c
    sead::Vector3f mSmashCameraPos1{};
};
KSYS_CHECK_SIZE_NX150(GolfBallRoot, 0x118);

}  // namespace uking::ai
