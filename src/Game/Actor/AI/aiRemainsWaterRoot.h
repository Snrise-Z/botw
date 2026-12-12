#pragma once

#include "Game/Actor/AI/aiRemainsRoot.h"
#include "Game/Actor/AI/aiRemainsWaterBattleInfo.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RemainsWaterRoot : public RemainsRoot {
    SEAD_RTTI_OVERRIDE(RemainsWaterRoot, RemainsRoot)
public:
    explicit RemainsWaterRoot(const InitArg& arg);
    ~RemainsWaterRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    void updateChildAction(bool onEnter) override;
    void changeToNormalAction() override;

protected:
    // aitree_variable at offset 0x50
    void* mRemainsWaterBattleInfo_a{};
    // 0x58
    RemainsWaterBattleInfo mBattleInfo;

    void changeChildByWaterRelicPhase(bool onEnter);
    s32 getWaterRelicPhase(bool onEnter);

    /// Registers this AI's battle info as the "RemainsWaterBattleInfo" tree variable.
    void registerBattleInfo();
    /// Unregisters this AI's battle info from the tree variable.
    void unregisterBattleInfo();
};

KSYS_CHECK_SIZE_NX150(RemainsWaterRoot, 0x98);

}  // namespace uking::ai
