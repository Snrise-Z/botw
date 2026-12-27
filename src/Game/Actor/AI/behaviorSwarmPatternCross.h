#pragma once

#include "Game/Actor/AI/behaviorNoisySwarmPattern.h"

namespace uking::behavior {

class SwarmPatternCross : public NoisySwarmPattern {
    SEAD_RTTI_OVERRIDE(SwarmPatternCross, NoisySwarmPattern)
public:
    explicit SwarmPatternCross(const InitArg& arg);
    ~SwarmPatternCross() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    void setSwarmPattern(act::Swarm* swarm, f32 speed) override;

    /* 0x50 */ const f32* mWidth{};
};
KSYS_CHECK_SIZE_NX150(SwarmPatternCross, 0x58);

}  // namespace uking::behavior
