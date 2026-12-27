#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class BowChildDeviceGaleArrow : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BowChildDeviceGaleArrow, ksys::act::ai::Action)
public:
    explicit BowChildDeviceGaleArrow(const InitArg& arg);
    ~BowChildDeviceGaleArrow() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    enum class State {
        Orbiting,
        WaitingToLaunch,
        Launched,
    };

    // static_param at offset 0x20
    const float* mMaxMoveSpeed_s{};
    // static_param at offset 0x28
    const float* mRotateSpeedMax_s{};
    // static_param at offset 0x30
    const float* mRotateAccel_s{};
    // static_param at offset 0x38
    const float* mRotateOffset_s{};
    // static_param at offset 0x40
    const sead::Vector3f* mCenterOffset_s{};
    // dynamic_param at offset 0x48
    int* mID_d{};
    // dynamic_param at offset 0x50
    float* mXRotateAngle_d{};
    // dynamic_param at offset 0x58
    ksys::act::BaseProcLink* mParentActor_d{};

    State mState = State::Orbiting;
    bool mOpenRequested{};
    f32 mOrbitAngle{};
    f32 mRotateSpeed{};
    f32 mMoveSpeed{};
    f32 mSpinAngle{};
    ksys::Timer mLaunchTimer;
};
KSYS_CHECK_SIZE_NX150(BowChildDeviceGaleArrow, 0x88);

}  // namespace uking::action
