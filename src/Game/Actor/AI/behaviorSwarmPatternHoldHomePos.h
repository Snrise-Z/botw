#pragma once

#include "Game/Actor/AI/behaviorSwarmPatternBase.h"

namespace uking::behavior {

class SwarmPatternHoldHomePos : public SwarmPatternBase {
    SEAD_RTTI_OVERRIDE(SwarmPatternHoldHomePos, SwarmPatternBase)
public:
    explicit SwarmPatternHoldHomePos(const InitArg& arg);
    ~SwarmPatternHoldHomePos() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    void setSwarmPattern(act::Swarm* swarm, f32 speed) override;

    /* 0x48 */ const s32* mRotateType{};
};
KSYS_CHECK_SIZE_NX150(SwarmPatternHoldHomePos, 0x50);

}  // namespace uking::behavior
