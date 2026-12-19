#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionAttack.h"
#include "Game/Actor/Action/actionAttackPartBindASController.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class AttackPartBind : public Attack {
    SEAD_RTTI_OVERRIDE(AttackPartBind, Attack)
public:
    explicit AttackPartBind(const InitArg& arg);
    ~AttackPartBind() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    AttackASController* getAttackASController() override { return &mController; }
    void playAttackAS() override;
    bool isAttackASFinished() override;

    // static_param at offset 0xd0
    const int* mASSlot_s{};
    // 0xd8
    AttackPartBindASController mController;
    /// Name of the AS that was playing when the bound attack animation was started.
    // 0x168
    sead::SafeString mCurrentASName{};
};
KSYS_CHECK_SIZE_NX150(AttackPartBind, 0x178);

}  // namespace uking::action
