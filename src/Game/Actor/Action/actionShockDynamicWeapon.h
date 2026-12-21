#pragma once

#include "Game/Actor/Action/actionShock.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ShockDynamicWeapon : public Shock {
    SEAD_RTTI_OVERRIDE(ShockDynamicWeapon, Shock)
public:
    explicit ShockDynamicWeapon(const InitArg& arg);
    ~ShockDynamicWeapon() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// @return whether the "DropWeapon" link references a live actor.
    bool canDropWeapon() override;
    /// Does nothing; the original leaves this override empty so that the weapon is only dropped
    /// by leave_() and calc_().
    void dropWeapon(const sead::Vector3f* pos) override;

protected:
    void calc_() override;

private:
    /// Drops the equipped weapon that the "DropWeapon" link references.
    void dropEquippedWeapon();

    // dynamic_param at offset 0x78
    ksys::act::BaseProcLink* mDropWeapon_d{};
    // dynamic_param at offset 0x80
    sead::Vector3f* mDropDir_d{};
    // 0x88
    bool mHasDroppedWeapon{};
};

}  // namespace uking::action
