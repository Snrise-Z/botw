#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::action {

class DemoBeastGanonGrudgeDrop : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DemoBeastGanonGrudgeDrop, ksys::act::ai::Action)
public:
    /// State of the actor that this action creates.
    enum State : s8 {
        /// Waiting for the created actor to be ready.
        WaitForCreatedActor = 0,
        Falling = 1,
    };

    explicit DemoBeastGanonGrudgeDrop(const InitArg& arg);
    ~DemoBeastGanonGrudgeDrop() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    sead::SafeString mGrudeRainObject_s{};
    // dynamic_param at offset 0x30
    int* mTimer_d{};
    // dynamic_param at offset 0x38
    sead::SafeString mASName_d{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mFallPoint1_d{};

    /* 0x50 */ ksys::act::BaseProcHandle mHandle;
    // Counts down the time until the created actor has fallen for long enough.
    /* 0x60 */ f32 mTimer{};
    /* 0x64 */ State mState{};
};
KSYS_CHECK_SIZE_NX150(DemoBeastGanonGrudgeDrop, 0x68);

}  // namespace uking::action
