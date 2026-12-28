#pragma once

#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionPriestBossCloneFastWarp.h"
#include "Game/Actor/actSiteBossChildActors.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace uking::action {

class PriestBossFastWarpMove : public PriestBossCloneFastWarp {
    SEAD_RTTI_OVERRIDE(PriestBossFastWarpMove, PriestBossCloneFastWarp)
public:
    explicit PriestBossFastWarpMove(const InitArg& arg);
    ~PriestBossFastWarpMove() override;

    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x28
    const float* mAfterImage0AppearFrame_s{};
    // static_param at offset 0x30
    const float* mAfterImage1AppearFrame_s{};
    // static_param at offset 0x38
    const float* mAppearFrame_s{};
    // static_param at offset 0x40
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x50
    float* mCurrentFrame_d{};
    // dynamic_param at offset 0x58
    bool* mIsCloseMove_d{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x68
    sead::Vector3f* mMoveDstPos_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mAfterImage0Pos_d{};
    // dynamic_param at offset 0x78
    sead::Vector3f* mAfterImage1Pos_d{};

private:
    struct AfterImageMessage {
        ksys::MesTransceiverId recipient;
        bool pending;
        SiteBossChildActors::AfterImagePayload payload;
    };
    KSYS_CHECK_SIZE_NX150(AfterImageMessage, 0x40);

    void warpActorTo(s32 index, const sead::Vector3f& start, const sead::Vector3f& end, f32 frame);

    /* 0x080 */ sead::SafeArray<AfterImageMessage, 6> mAfterImages{};
    /* 0x200 */ s32 mFramesUntilHidden{};
    /* 0x204 */ ksys::Timer mFrameTimer;
    /* 0x210 */ ksys::Timer mAfterImage0Timer;
    /* 0x21c */ ksys::Timer mAfterImage1Timer;
    /* 0x228 */ u8 mPreparedMask{};
    /* 0x22c */ sead::Vector3f mStartPos{0.0f, 0.0f, 0.0f};
    /* 0x238 */ sead::Matrix33f mRotationMtx;
};
KSYS_CHECK_SIZE_NX150(PriestBossFastWarpMove, 0x260);

}  // namespace uking::action
