#pragma once

#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SandwormRoam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SandwormRoam, ksys::act::ai::Ai)
public:
    explicit SandwormRoam(const InitArg& arg);
    ~SandwormRoam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Switches to the "jump" child, targeting a position slightly in front of the actor.
    void changeToJumpChild();

    /// Whether the actor's map object is placed on at least one rail.
    bool hasRails() const;
    /// Restarts the jump countdown with a random duration in
    /// [JumpTimerBase, JumpTimerBase + JumpTimerRand).
    KSYS_ALWAYS_INLINE void resetJumpTimer();

    // static_param at offset 0x38
    const float* mJumpTimerBase_s{};
    // static_param at offset 0x40
    const float* mJumpTimerRand_s{};
    // static_param at offset 0x48
    const float* mJumpDistanceXZ_s{};
    // 0x50
    ActorTimer mTimer;
};
KSYS_CHECK_SIZE_NX150(SandwormRoam, 0x68);

}  // namespace uking::ai
