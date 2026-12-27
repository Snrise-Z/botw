#pragma once

#include "Game/Actor/AI/aiForestGiantReaction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StalGiantEnemyReaction : public ForestGiantReaction {
    SEAD_RTTI_OVERRIDE(StalGiantEnemyReaction, ForestGiantReaction)
public:
    explicit StalGiantEnemyReaction(const InitArg& arg);
    ~StalGiantEnemyReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool isDead() override;
    void changeToBlownOff(ksys::act::ai::InlineParamPack* params) override;
    void changeToCollapse(ksys::act::ai::InlineParamPack* params) override;
};
KSYS_CHECK_SIZE_NX150(StalGiantEnemyReaction, 0xc8);

}  // namespace uking::ai
