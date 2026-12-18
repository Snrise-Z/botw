#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class ForkEmitShockWave : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkEmitShockWave, ksys::act::ai::Action)
public:
    explicit ForkEmitShockWave(const InitArg& arg);
    ~ForkEmitShockWave() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the shock wave actor is ready to be emitted this frame.
    virtual bool shouldEmit();
    /// Writes the transform the shock wave actor should be emitted at.
    virtual bool getEmitMtx(sead::Matrix34f* mtx) = 0;

    /// Creates the shock wave actor, or returns null if it could not be created.
    ksys::act::Actor* createShockWaveActor();
    /// Returns whether the existing shock wave actor @a actor can be reused instead of creating a
    /// new one.
    bool canReuseShockWaveActor(ksys::act::Actor* actor);
    /// Emits and configures the shock wave actor at @a mtx.
    void emitShockWaveActor(const sead::Matrix34f& mtx);

    // static_param at offset 0x20
    const int* mPower_s{};
    // static_param at offset 0x28
    const int* mAttackIntensity_s{};
    // static_param at offset 0x30
    const int* mEmitIntervalTime_s{};
    // static_param at offset 0x38
    const int* mAtMinDamage_s{};
    // static_param at offset 0x40
    const float* mMaxScale_s{};
    // static_param at offset 0x48
    const float* mScaleTime_s{};
    // static_param at offset 0x50
    const bool* mIsGuardPierce_s{};
    // static_param at offset 0x58
    const bool* mIsForceGuardBreak_s{};
    // static_param at offset 0x60
    const bool* mIsIniviciblePierce_s{};
    // static_param at offset 0x68
    const bool* mIsHeavy_s{};
    // static_param at offset 0x70
    sead::SafeString mShockWaveActorName_s{};
    // static_param at offset 0x80
    sead::SafeString mShockWavePartsKey_s{};
    /// Whether the shock wave actor has already been emitted at least once.
    /* 0x90 */ bool mIsEmitted{};
    /// Link to the standalone shock wave actor, if it was emitted as such.
    /* 0x98 */ ksys::act::BaseProcLink mShockWaveActorLink;
    /// Timer that counts down the interval between shock wave emissions.
    /* 0xa8 */ ksys::Timer mTimer;
};

KSYS_CHECK_SIZE_NX150(ForkEmitShockWave, 0xb8);

}  // namespace uking::action
