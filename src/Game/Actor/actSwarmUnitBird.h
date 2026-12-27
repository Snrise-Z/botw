#pragma once

#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

/// A bird steers towards a moving point on its own circle instead of following the formation.
class SwarmUnitBird : public SwarmUnitBase {
    SEAD_RTTI_OVERRIDE(SwarmUnitBird, SwarmUnitBase)
public:
    SwarmUnitBird();
    ~SwarmUnitBird() override;
    bool initModel(ksys::act::Actor* actor, sead::Heap* heap) override;
    void reset() override;
    void calc() override;
    void applyVelocity() override;
    void release() override;

    void randomizeBankAngle();
    void randomizePhase();
    void resetWander();
    void updateCircleTarget();
    void steerTowardTarget();
    void startFlee(const sead::Vector3f& source);

    enum class Mode : s32 { Wander, Flee };

    /* 0xd4 */ ksys::Timer mWanderTimer;
    /* 0xe0 */ f32 mCircleRadius = 30.0f;
    /* 0xe4 */ f32 mBankAngle{};
    /* 0xe8 */ f32 mHeightOffset{};
    /* 0xec */ f32 mSpeed = 1.0f;
    /* 0xf0 */ f32 mPhase{};
    /* 0xf4 */ Mode mMode = Mode::Wander;
};
KSYS_CHECK_SIZE_NX150(SwarmUnitBird, 0xf8);

}  // namespace uking::act
