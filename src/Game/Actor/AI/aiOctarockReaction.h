#pragma once

#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class OctarockReaction : public EnemyDefaultReaction {
    SEAD_RTTI_OVERRIDE(OctarockReaction, EnemyDefaultReaction)
public:
    explicit OctarockReaction(const InitArg& arg);
    ~OctarockReaction() override;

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
    void changeToGust(ksys::act::ai::InlineParamPack* params) override;
    void changeToDead(ksys::act::ai::InlineParamPack* params) override;

    // static_param at offset 0x68
    const bool* mIsWigBreackByGust_s{};
    // aitree_variable at offset 0x70
    void* mOctarockFormChangeUnit_a{};
};

}  // namespace uking::ai
