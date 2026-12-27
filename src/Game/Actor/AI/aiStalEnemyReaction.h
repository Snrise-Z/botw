#pragma once

#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StalEnemyReaction : public EnemyDefaultReaction {
    SEAD_RTTI_OVERRIDE(StalEnemyReaction, EnemyDefaultReaction)
public:
    explicit StalEnemyReaction(const InitArg& arg);
    ~StalEnemyReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool isDead() override;
    void changeToBlownOff(ksys::act::ai::InlineParamPack* params) override;
    void changeToCollapse(ksys::act::ai::InlineParamPack* params) override;
    void changeToBigFall(ksys::act::ai::InlineParamPack* params) override;
};
KSYS_CHECK_SIZE_NX150(StalEnemyReaction, 0x68);

}  // namespace uking::ai
