#pragma once

#include "Game/Actor/AI/aiFlyingEnemyFindPlayer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class BeeSwarmFindPlayer : public FlyingEnemyFindPlayer {
    SEAD_RTTI_OVERRIDE(BeeSwarmFindPlayer, FlyingEnemyFindPlayer)
public:
    explicit BeeSwarmFindPlayer(const InitArg& arg);
    ~BeeSwarmFindPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;
    bool tryChangeChildInBattle() override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(BeeSwarmFindPlayer, 0x140);

}  // namespace uking::ai
