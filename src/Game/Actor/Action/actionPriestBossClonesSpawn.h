#pragma once

#include "Game/Actor/Action/actionMessageSenderPriestBossCloneCtrl.h"
#include "Game/Actor/Action/actionPriestBossClonesSpawnForDemo.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PriestBossClonesSpawn : public PriestBossClonesSpawnForDemo {
    SEAD_RTTI_OVERRIDE(PriestBossClonesSpawn, PriestBossClonesSpawnForDemo)
public:
    explicit PriestBossClonesSpawn(const InitArg& arg);
    ~PriestBossClonesSpawn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool canFinish() override;

    /// Registers the spawned clone with the PriestBoss fight's shared AI unit, once.
    void registerWithMetaAIUnit();

protected:
    void calc_() override;

    // static_param at offset 0x88
    sead::SafeString mASNameForAITree_s{};
    // dynamic_param at offset 0x98
    int* mDelayFrame_d{};
    // 0xa0
    MessageSenderPriestBossCloneCtrl mSender;
    // 0xd8: whether registerWithMetaAIUnit() already did its work.
    bool mRegisteredWithMetaAIUnit{};
    // 0xd9: whether the move-freeze flag set for a zero delay still has to be cleared.
    bool mPendingActorFlagReset{};
};
KSYS_CHECK_SIZE_NX150(PriestBossClonesSpawn, 0xe0);

}  // namespace uking::action
