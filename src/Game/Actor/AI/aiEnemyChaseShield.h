#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::act {
class NavSearchControl;
}

namespace uking::ai {

class EnemyChaseShield : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyChaseShield, ksys::act::ai::Ai)
public:
    explicit EnemyChaseShield(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    void changeToRotateChild();
    void releaseShieldSlotAndFail();
    void changeToChase();
    void changeToAcquireChild();
    void changeToNaviChaseChild();
    void setNavGoalToShieldPos();
    void getShieldOrTargetPos(sead::Vector3f* out) const;

    // dynamic_param at offset 0x38
    ksys::act::BaseProcLink* mTargetWeapon_d{};
    // static_param at offset 0x40
    const int* mEquipItemSearchIdx_s{};
    // static_param at offset 0x48
    const float* mTurnAng_s{};
    // static_param at offset 0x50
    const float* mShieldReachDist_s{};

    uking::act::NavSearchControl* mSearchControl{};
};
KSYS_CHECK_SIZE_NX150(EnemyChaseShield, 0x60);

}  // namespace uking::ai
