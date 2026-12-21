#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class LastBossFlyWait : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LastBossFlyWait, ksys::act::ai::Action)
public:
    explicit LastBossFlyWait(const InitArg& arg);
    ~LastBossFlyWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;
    /// Writes the transform that keeps the actor hovering in place to @a mtx.
    virtual void calcFlyWaitMtx(sead::Matrix34f* mtx);
    /// Returns the hover height the action currently targets; other code can adjust it to make
    /// the actor rise or sink while it is waiting.
    virtual f32* getBaseHeightPtr();
    /// Reacts to the AS trigger event queried in calc_(); the default does nothing.
    virtual void onASTriggerEvent() {}

    // static_param at offset 0x20
    const int* mDamageCounter_s{};
    // static_param at offset 0x28
    const float* mAmplitude_s{};
    // static_param at offset 0x30
    const float* mTime_s{};
    // static_param at offset 0x38
    const float* mMoveRate_s{};
    // static_param at offset 0x40
    const float* mEndTime_s{};
    // static_param at offset 0x48
    const float* mEndTimeRandRange_s{};
    // static_param at offset 0x50
    const float* mBaseYOffset_s{};
    // static_param at offset 0x58
    const bool* mIsChemicalOff_s{};
    // static_param at offset 0x60
    sead::SafeString mWaitAS_s{};
    // dynamic_param at offset 0x70
    bool* mIsResetEndTime_d{};

    // 0x78: counts down the time until the hover amplitude flips direction.
    ksys::Timer mTimer;
    // 0x84: counts down the time until the action ends; a negative EndTime disables it.
    ksys::Timer mEndTimer;
    // 0x90
    f32 mBaseHeight{};
    // 0x94: scales the hover amplitude and is negated every time mTimer ends.
    f32 mAmplitudePhase{};
    // 0x98
    s32 mDamageCount{};
};
KSYS_CHECK_SIZE_NX150(LastBossFlyWait, 0xa0);

}  // namespace uking::action
