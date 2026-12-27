#pragma once

#include "Game/Actor/AI/behaviorNoisySwarmPattern.h"

namespace uking::behavior {

class SwarmPatternDisc : public NoisySwarmPattern {
    SEAD_RTTI_OVERRIDE(SwarmPatternDisc, NoisySwarmPattern)
public:
    explicit SwarmPatternDisc(const InitArg& arg);
    ~SwarmPatternDisc() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    void setSwarmPattern(act::Swarm* swarm, f32 speed) override;

    /* 0x50 */ const f32* mRadius{};
};
KSYS_CHECK_SIZE_NX150(SwarmPatternDisc, 0x58);

}  // namespace uking::behavior
