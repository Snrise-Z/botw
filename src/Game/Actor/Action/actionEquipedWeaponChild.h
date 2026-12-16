#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionBindAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EquipedWeaponChild : public BindAction {
    SEAD_RTTI_OVERRIDE(EquipedWeaponChild, BindAction)
public:
    explicit EquipedWeaponChild(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void playBindAS() override;
    ksys::act::Actor* getBindParentActor() override;

    /// Writes the scale of the parent actor to @a scale if it is a weapon held by an enemy.
    void getScaleFromEnemyHeldBowParent(sead::Vector3f* scale);

    // static_param at offset 0xd8
    const bool* mIsChangeScale_s{};
    /// The scale the actor had before enter_ applied the parent's scale; restored by leave_.
    // offset 0xe0
    sead::Vector3f mSavedScale{0, 0, 0};
};
KSYS_CHECK_SIZE_NX150(EquipedWeaponChild, 0xf0);

}  // namespace uking::action
