#pragma once

#include "Game/Actor/Action/actionBattleCloseExplosivesAvoidRunDamageCallback.h"
#include "Game/Actor/Action/actionBattleCloseMoveAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BattleCloseExplosivesAvoidRun : public BattleCloseMoveAction {
    SEAD_RTTI_OVERRIDE(BattleCloseExplosivesAvoidRun, BattleCloseMoveAction)
public:
    friend class BattleCloseExplosivesAvoidRunDamageCallback;
    explicit BattleCloseExplosivesAvoidRun(const InitArg& arg);
    ~BattleCloseExplosivesAvoidRun() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calcAvoidNearbyActorsOffset(sead::Vector3f* offset) override;

    // static_param at offset 0xa8
    const float* mDamageIgnoreDist_s{};
    // 0xb0
    BattleCloseExplosivesAvoidRunDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(BattleCloseExplosivesAvoidRun, 0xe0);

}  // namespace uking::action
