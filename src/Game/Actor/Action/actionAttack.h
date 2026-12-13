#pragma once

#include "Game/Actor/Action/actionAttackASController.h"
#include "Game/Actor/Action/actionStoppingAttackBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class Attack : public StoppingAttackBase {
    SEAD_RTTI_OVERRIDE(Attack, StoppingAttackBase)
public:
    explicit Attack(const InitArg& arg);
    ~Attack() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    AttackASController* getAttackASController() override { return &mAttackASController; }
    virtual void playAttackAS();
    virtual bool isAttackASFinished();
    virtual u32 getAttackType();

    // static_param at offset 0x30
    sead::SafeString mASName_s{};
    // offset 0x40
    AttackASController mAttackASController;
};

}  // namespace uking::action
