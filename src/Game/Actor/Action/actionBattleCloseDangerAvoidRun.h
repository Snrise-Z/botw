#pragma once

#include "Game/Actor/Action/actionBattleCloseExplosivesAvoidRun.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BattleCloseDangerAvoidRun : public BattleCloseExplosivesAvoidRun {
    SEAD_RTTI_OVERRIDE(BattleCloseDangerAvoidRun, BattleCloseExplosivesAvoidRun)
public:
    explicit BattleCloseDangerAvoidRun(const InitArg& arg);
    ~BattleCloseDangerAvoidRun() override;

    void loadParams_() override;

protected:
    void calcAvoidNearbyActorsOffset(sead::Vector3f* offset) override;

    // static_param at offset 0xe0
    const float* mAvoidSubAngle_s{};
};
KSYS_CHECK_SIZE_NX150(BattleCloseDangerAvoidRun, 0xe8);

}  // namespace uking::action
