#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinBattleRange : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(AssassinBattleRange, EnemyBattle)
public:
    explicit AssassinBattleRange(const InitArg& arg);
    ~AssassinBattleRange() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    bool changeToSubstitutionChild();

    // static_param at offset 0x90
    const int* mScapeGoatCheckInterval_s{};
    // static_param at offset 0x98
    const int* mServiceCheckInterval_s{};
    // static_param at offset 0xa0
    const int* mServicePer_s{};
    // static_param at offset 0xa8
    const float* mScapeGoatPer_s{};
    // static_param at offset 0xb0
    const float* mServiceDist_s{};
    // 0xb8
    f32 mScapeGoatTimer{};
    // 0xbc
    f32 mServiceTimer{};
    // Not read by any decompiled function; only default-initialised.
    // 0xc0
    bool _c0{};
};
KSYS_CHECK_SIZE_NX150(AssassinBattleRange, 0xc8);

}  // namespace uking::ai
