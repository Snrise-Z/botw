#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::act {
class Enemy;
}  // namespace uking::act

namespace uking::ai {

class GuardianAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GuardianAI, ksys::act::ai::Ai)
public:
    explicit GuardianAI(const InitArg& arg);
    ~GuardianAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Returns the actor this AI controls if it is a Guardian, not a component's parent.
    uking::act::Enemy* getGuardian();
    void setMode(s32 mode);

    /// Returns whether the enemy's target is within the range at which the Guardian fights it.
    bool isTargetInFightRange();

protected:
    void calc_() override;
};

/// Copies the target position from the Guardian or its connected calculation parent.
bool getGuardianTargetPos(GuardianAI* ai, sead::Vector3f* pos);
/// Reads the separate position used for sound reactions, not the latest hearing sensor sample.
bool getGuardianSoundReactionTargetPos(GuardianAI* ai, sead::Vector3f* pos);
void setGuardianStateBit(GuardianAI* ai, bool enabled);

}  // namespace uking::ai
