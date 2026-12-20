#pragma once

#include "Game/Actor/AI/aiPriestBoss.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PriestBossStageRotationSelector : public PriestBoss {
    SEAD_RTTI_OVERRIDE(PriestBossStageRotationSelector, PriestBoss)
public:
    explicit PriestBossStageRotationSelector(const InitArg& arg);
    ~PriestBossStageRotationSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // 0x40: whether the boss battle room is rotating, as last read from the unit's flags.
    bool mIsBossBattleRoomRotating{};
    // 0x41: value mIsBossBattleRoomRotating had before calc_ updated it.
    bool mWasBossBattleRoomRotating{};
};
KSYS_CHECK_SIZE_NX150(PriestBossStageRotationSelector, 0x48);

}  // namespace uking::ai
