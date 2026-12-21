#pragma once

#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MiniGolemReaction : public EnemyDefaultReaction {
    SEAD_RTTI_OVERRIDE(MiniGolemReaction, EnemyDefaultReaction)
public:
    explicit MiniGolemReaction(const InitArg& arg);
    ~MiniGolemReaction() override;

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

    // aitree_variable at offset 0x68
    void* mGolemChemicalController_a{};
};
KSYS_CHECK_SIZE_NX150(MiniGolemReaction, 0x70);

}  // namespace uking::ai
