#pragma once

#include "Game/Actor/AI/behaviorNoisySwarmPattern.h"

namespace uking::behavior {

class SwarmPatternBeeAttack : public NoisySwarmPattern {
    SEAD_RTTI_OVERRIDE(SwarmPatternBeeAttack, NoisySwarmPattern)
public:
    explicit SwarmPatternBeeAttack(const InitArg& arg);
    ~SwarmPatternBeeAttack() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    void setSwarmPattern(act::Swarm* swarm, f32 speed) override;

    /* 0x50 */ const f32* mDepth{};
    /* 0x58 */ const f32* mWidth{};
};
KSYS_CHECK_SIZE_NX150(SwarmPatternBeeAttack, 0x60);

}  // namespace uking::behavior
