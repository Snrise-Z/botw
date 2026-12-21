#pragma once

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

    /// Returns the actor this AI controls, if it is an enemy.
    uking::act::Enemy* getGuardian();

    /// Returns whether the enemy's target is within the range at which the Guardian fights it.
    bool isTargetInFightRange();

protected:
    void calc_() override;
};

}  // namespace uking::ai
