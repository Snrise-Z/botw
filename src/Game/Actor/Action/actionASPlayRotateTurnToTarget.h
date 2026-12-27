#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::action {

class ASPlayRotateTurnToTarget : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ASPlayRotateTurnToTarget, ksys::act::ai::Action)
public:
    explicit ASPlayRotateTurnToTarget(const InitArg& arg);
    ~ASPlayRotateTurnToTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void updateVelocity();
    virtual void startTurnToTarget(ksys::act::Actor* actor, f32 duration);
    virtual void updateTurnToTarget();

    // static_param at offset 0x20
    const float* mAngSpd_s{};
    // static_param at offset 0x28
    const bool* mIsJumpType_s{};
    // static_param at offset 0x30
    const bool* mIsChangeable_s{};
    // static_param at offset 0x38
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};

    sead::Vector3f mTurnAxis = sead::Vector3f::ey;  // 0x50
    u8 _5c[0xc]{};                                  // 0x5c
    f32 mRemainingFrames = 0.0f;                    // 0x68
    f32 mTurnRate = 0.0f;                           // 0x6c
    bool mPassedTarget = false;                     // 0x70
    u8 _71[0x7];                                    // 0x71
};
KSYS_CHECK_SIZE_NX150(ASPlayRotateTurnToTarget, 0x78);

}  // namespace uking::action
