#pragma once

#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AirOctaReaction : public EnemyDefaultReaction {
    SEAD_RTTI_OVERRIDE(AirOctaReaction, EnemyDefaultReaction)
public:
    explicit AirOctaReaction(const InitArg& arg);
    ~AirOctaReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleDamageInCurrentState(uking::act::DamageManagerBase* damage_mgr,
                                    s32 damage_type) override;
    void changeToDamageReaction(uking::act::DamageManagerBase* damage_mgr, s32 damage_type,
                                bool is_silent_kill,
                                ksys::act::ai::InlineParamPack* params) override;
    void changeToDead(ksys::act::ai::InlineParamPack* params) override;

    // aitree_variable at offset 0x68
    void* mAirOctaDataMgr_a{};
};

}  // namespace uking::ai
