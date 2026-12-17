#pragma once

#include "Game/Actor/actGuardianMoveBase.h"
#include "Game/Actor/actGuardianMoveDirCalc.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GuardianActionBase : public ksys::act::ai::Action, public uking::act::GuardianMoveDirCalc {
    SEAD_RTTI_OVERRIDE(GuardianActionBase, ksys::act::ai::Action)
public:
    explicit GuardianActionBase(const InitArg& arg);
    ~GuardianActionBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Returns the actor that this action controls, if it is an enemy.
    uking::act::Enemy* getGuardian();
    /// Returns the guardian that this action controls, if any.
    uking::act::Guardian* getGuardianActor();
    /// Returns the movement controller of the guardian that this action controls, if any.
    uking::act::GuardianMoveBase* getGuardianMoveController();

protected:
    void calc_() override;
};

}  // namespace uking::action
