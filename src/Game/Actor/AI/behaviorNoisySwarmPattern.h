#pragma once

#include "Game/Actor/AI/behaviorSwarmPatternBase.h"

namespace uking::behavior {

/// Adds noise to each unit's formation position before moving the unit towards it.
class NoisySwarmPattern : public SwarmPatternBase {
    SEAD_RTTI_OVERRIDE(NoisySwarmPattern, SwarmPatternBase)
public:
    explicit NoisySwarmPattern(const InitArg& arg);
    ~NoisySwarmPattern() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    void setSwarmPattern(act::Swarm* swarm, f32 speed) override;

private:
    /* 0x48 */ const f32* mNoiseMax{};
};
KSYS_CHECK_SIZE_NX150(NoisySwarmPattern, 0x50);

}  // namespace uking::behavior
