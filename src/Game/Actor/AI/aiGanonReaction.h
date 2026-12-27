#pragma once

#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GanonReaction : public EnemyDefaultReaction {
    SEAD_RTTI_OVERRIDE(GanonReaction, EnemyDefaultReaction)
public:
    explicit GanonReaction(const InitArg& arg);
    ~GanonReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleDamageInCurrentState(uking::act::DamageManagerBase* damage_mgr,
                                    s32 damage_type) override;
    bool handleDamageWithoutFlinch(s32 damage_type) override;
    void changeToBlownOff(ksys::act::ai::InlineParamPack* params) override;

    bool mSuppressDamageInCurrentState{};
};
KSYS_CHECK_SIZE_NX150(GanonReaction, 0x68);

}  // namespace uking::ai
