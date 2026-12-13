#pragma once

#include "Game/Actor/Action/actionRegistedActorSetActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class RegistedActorAllDeadCheckBase : public RegistedActorSetActionBase {
    SEAD_RTTI_OVERRIDE(RegistedActorAllDeadCheckBase, RegistedActorSetActionBase)
public:
    explicit RegistedActorAllDeadCheckBase(const InitArg& arg);
    ~RegistedActorAllDeadCheckBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Whether the actor registered in @a link is still alive.
    virtual bool isRegisteredActorAlive(ksys::act::BaseProcLink* link);

protected:
    void calc_() override;
};

}  // namespace uking::action
