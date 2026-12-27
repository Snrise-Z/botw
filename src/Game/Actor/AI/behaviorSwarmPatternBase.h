#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {
class Swarm;
}

namespace uking::behavior {

/// Installs a formation's movement settings while the behavior is active.
class SwarmPatternBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SwarmPatternBase, ksys::act::ai::Behavior)
public:
    explicit SwarmPatternBase(const InitArg& arg);
    ~SwarmPatternBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    virtual void setSwarmPattern(act::Swarm* swarm, f32 speed);

private:
    /* 0x28 */ const f32* mSpeed{};
    /* 0x30 */ const f32* mAccRateMin{};
    /* 0x38 */ const f32* mAccRateMax{};
    /* 0x40 */ const bool* mIsAutoMove{};
};
KSYS_CHECK_SIZE_NX150(SwarmPatternBase, 0x48);

}  // namespace uking::behavior
