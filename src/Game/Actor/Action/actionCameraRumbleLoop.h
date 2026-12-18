#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraRumbleLoop : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(CameraRumbleLoop, ksys::act::ai::Action)
public:
    explicit CameraRumbleLoop(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;
    void onPreDelete() override;
    bool hasPreDeleteCb() override;

protected:
    bool handleMessage_(const ksys::Message& message) override;

    /// Message sent by the vibration system when a request was given a vibration id; the payload
    /// is the id, which the action shares with its siblings through the CamVibId variable.
    static constexpr u32 cVibrationIdMessageType = 0x02000001;

    // dynamic2_param at offset 0x20
    int* mPattern_d{};
    // dynamic2_param at offset 0x28
    float* mPower_d{};
    // dynamic2_param at offset 0x30
    bool* mSideways_d{};
    // aitree_variable at offset 0x38
    int* mCamVibId_a{};
};

}  // namespace uking::action
