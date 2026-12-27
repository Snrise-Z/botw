#pragma once

#include "Game/Actor/AI/behaviorNoisySwarmPattern.h"

namespace uking::behavior {

class SwarmPatternDoubleRing : public NoisySwarmPattern {
    SEAD_RTTI_OVERRIDE(SwarmPatternDoubleRing, NoisySwarmPattern)
public:
    explicit SwarmPatternDoubleRing(const InitArg& arg);
    ~SwarmPatternDoubleRing() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    void setSwarmPattern(act::Swarm* swarm, f32 speed) override;

    /* 0x50 */ const f32* mRadius{};
    /* 0x58 */ const f32* mCenterOffsetHalf{};
};
KSYS_CHECK_SIZE_NX150(SwarmPatternDoubleRing, 0x60);

}  // namespace uking::behavior
