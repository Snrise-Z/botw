#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class ForkFollowGround : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkFollowGround, ksys::act::ai::Action)
public:
    explicit ForkFollowGround(const InitArg& arg);
    ~ForkFollowGround() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void updateFollowGround(ksys::phys::CharacterController* cc);
    virtual void updateGroundNormal(ksys::phys::CharacterController* cc);

    // static_param at offset 0x20
    const int* mUpdateFrameCountAfterNoMove_s{};
    // static_param at offset 0x28
    const float* mRotSpd_s{};
    // static_param at offset 0x30
    const float* mBaseRotRatio_s{};
    // static_param at offset 0x38
    const float* mUpdateTargetUpDirMinAngle_s{};
    // static_param at offset 0x40
    const float* mUpdateTargetUpDirRatio_s{};

    /* 0x48 */ sead::Vector3f mTargetUpDir;
    /* 0x54 */ sead::Vector3f mLastPos;
    /* 0x60 */ ksys::Timer mUpdateTimer;
    /* 0x6c */ sead::Matrix33f mRotationMtx;
    /* 0x90 */ f32 mRotSpd = 0.0f;
};
KSYS_CHECK_SIZE_NX150(ForkFollowGround, 0x98);

}  // namespace uking::action
