#pragma once

#include "Game/Actor/AI/behaviorSwarmPatternBase.h"
#include "KingSystem/System/Timer.h"

namespace uking::behavior {

class SwarmPatternMovingSphere : public SwarmPatternBase {
    SEAD_RTTI_OVERRIDE(SwarmPatternMovingSphere, SwarmPatternBase)
public:
    explicit SwarmPatternMovingSphere(const InitArg& arg);
    ~SwarmPatternMovingSphere() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    void setSwarmPattern(act::Swarm* swarm, f32 speed) override;

    /* 0x48 */ const s32* mUseSubActorNum{};
    /* 0x50 */ const f32* mRadius{};
    /* 0x58 */ const f32* mCycleSpeed{};
    /* 0x60 */ ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(SwarmPatternMovingSphere, 0x70);

}  // namespace uking::behavior
