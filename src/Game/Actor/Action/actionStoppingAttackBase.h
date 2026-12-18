#pragma once

#include "Game/Actor/Action/actionStopBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AttackASController;

class StoppingAttackBase : public StopBase {
    SEAD_RTTI_OVERRIDE(StoppingAttackBase, StopBase)
public:
    explicit StoppingAttackBase(const InitArg& arg);
    ~StoppingAttackBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual AttackASController* getAttackASController() { return nullptr; }
};
KSYS_CHECK_SIZE_NX150(StoppingAttackBase, 0x30);

}  // namespace uking::action
