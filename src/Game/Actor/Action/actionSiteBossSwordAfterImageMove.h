#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiSiteBossSwordAfterImageUnit.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class SiteBossSwordAfterImageMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SiteBossSwordAfterImageMove, ksys::act::ai::Action)
public:
    explicit SiteBossSwordAfterImageMove(const InitArg& arg);
    ~SiteBossSwordAfterImageMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Payload of the "move to position" message sent to the sword after-images.
    struct Payload {
        /* 0x00 */ ksys::act::Actor* mOwnerActor;
        /* 0x08 */ sead::Vector3f mPos;
        /* 0x14 */ f32 mFrame;
        /* 0x18 */ bool mIsFlagSet;
        /* 0x19 */ bool mIsShieldRepair;
        /* 0x1a */ bool mIsElecSword;
        /* 0x1b */ bool mIsElecShield;
    };

private:
    // static_param at offset 0x20
    const float* mMoveFrame_s{};
    // map_unit_param at offset 0x28
    const int* mPatternID_m{};
    // aitree_variable at offset 0x30
    void* mSiteBossSwordAfterImageUnit_a{};
    // 0x38
    ksys::Timer mTimer{};
    // 0x44
    sead::Vector3f mStartPos;
    // 0x50
    sead::Vector3f mTargetPos;
    // 0x5c
    bool mIsMoving{};
    // 0x5d
    bool mIsFlagSet{};
    // 0x5e
    bool mIsShieldRepair{};
    // 0x5f
    bool mPlayShieldAS{};
    // 0x60
    SiteBossSwordAfterImageUnit mUnit;

    static constexpr u32 cMoveMessageType = 0x0800004d;
};
KSYS_CHECK_SIZE_NX150(SiteBossSwordAfterImageMove, 0x70);

}  // namespace uking::action
