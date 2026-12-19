#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionAttackASController.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Attack controller that binds the attack animation to an explicit sequence slot and makes the
/// equipped weapon limp when the attack starts.
class AttackPartBindASController : public AttackASController {
    SEAD_RTTI_OVERRIDE(AttackPartBindASController, AttackASController)
public:
    explicit AttackPartBindASController(ksys::act::ai::ActionBase* owner);

    void enter(ksys::act::ai::InlineParamPack* params) override;
    void loadWeaponIdxParam() override;
    s32 getASSlot() override;
    bool checkAttackStartASEvent(const sead::SafeString& as_name) override;
    bool checkAttackEndASEvent() override;

    /// Sequence slot the attack animation is bound to.
    /* 0x8c */ s32 mASSlot{};
};
KSYS_CHECK_SIZE_NX150(AttackPartBindASController, 0x90);

}  // namespace uking::action
