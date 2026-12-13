#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/Action/actionASController.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Drives the attack animation state machine and reports the end of the attack AS.
class AttackASController : public ASController {
    SEAD_RTTI_OVERRIDE(AttackASController, ASController)
public:
    explicit AttackASController(ksys::act::ai::ActionBase* owner);
    ~AttackASController() override = default;

    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    /* 0x18 */ u64 _18{};
    /* 0x20 */ u64 _20{};
    /* 0x28 */ u64 _28{};
    /* 0x30 */ u64 _30{};
    /* 0x38 */ u64 _38{};
    /* 0x40 */ u64 _40{};
    /* 0x48 */ u64 _48{};
    /* 0x50 */ u64 _50{};
    /* 0x58 */ u32 _58{1};
    /* 0x5c */ u32 _5c{};
    /* 0x60 */ ksys::act::DamageCallback mDamageCallback;
    /* 0x88 */ s16 _88{};
};
KSYS_CHECK_SIZE_NX150(AttackASController, 0x90);

}  // namespace uking::action
