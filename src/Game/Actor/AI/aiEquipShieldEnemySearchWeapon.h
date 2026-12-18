#pragma once

#include "Game/Actor/AI/aiEnemySearch.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class EquipShieldEnemySearchWeapon : public EnemySearch {
    SEAD_RTTI_OVERRIDE(EquipShieldEnemySearchWeapon, EnemySearch)
public:
    explicit EquipShieldEnemySearchWeapon(const InitArg& arg);
    ~EquipShieldEnemySearchWeapon() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void onNoWeaponFound() override;
    void changeToLookAround() override;
    bool canEquipWeapon(const ksys::act::BaseProcLink& link) override;

    // 0x6e8
    bool mIsLookingAround = false;
};
KSYS_CHECK_SIZE_NX150(EquipShieldEnemySearchWeapon, 0x6f0);

}  // namespace uking::ai
