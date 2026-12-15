#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LandHumEnemyFindBaitWeapon : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LandHumEnemyFindBaitWeapon, ksys::act::ai::Ai)
public:
    explicit LandHumEnemyFindBaitWeapon(const InitArg& arg);
    ~LandHumEnemyFindBaitWeapon() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    void changeToDiscardChild();
    bool isChangeable() const override;

protected:
    // dynamic_param at offset 0x38
    ksys::act::BaseProcLink* mTargetWeapon_d{};
};
KSYS_CHECK_SIZE_NX150(LandHumEnemyFindBaitWeapon, 0x40);

}  // namespace uking::ai
