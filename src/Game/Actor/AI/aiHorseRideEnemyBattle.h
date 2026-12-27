#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseRideEnemyBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(HorseRideEnemyBattle, EnemyBattle)
public:
    explicit HorseRideEnemyBattle(const InitArg& arg);
    ~HorseRideEnemyBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool isTargetInAttackAngle() override;

protected:
    // static_param at offset 0x90
    const int* mWeaponIdx_s{};
    // static_param at offset 0x98
    const float* mAttackRadius_s{};
};
KSYS_CHECK_SIZE_NX150(HorseRideEnemyBattle, 0xa0);

}  // namespace uking::ai
