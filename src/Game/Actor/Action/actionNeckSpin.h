#pragma once

#include "Game/Actor/Action/actionStopASPlay.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class NeckSpin : public StopASPlay {
    SEAD_RTTI_OVERRIDE(NeckSpin, StopASPlay)
public:
    explicit NeckSpin(const InitArg& arg);
    ~NeckSpin() override = default;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Returns the spin speed that is applied to the neck rotation.
    virtual f32 getSpinSpeed() const;
    /// Advances the neck rotation by the spin speed.
    virtual void updateNeckSpin();

protected:
    void calc_() override;

    // static_param at offset 0x48
    const float* mSpinSpeed_s{};
    // static_param at offset 0x50
    const float* mNeckUDAngle_s{};
    // 0x58
    ksys::VFRValue mSpinSpeedVFR;
    // 0x64
    f32 mNeckAngle{};
};

}  // namespace uking::action
