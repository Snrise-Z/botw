#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/Action/actionASController.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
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

public:
    /* 0x18 */ u64 _18{};
    /* 0x20 */ u64 _20{};
    /* 0x28 */ u64 _28{};
    /* 0x30 */ u64 _30{};
    /* 0x38 */ u64 _38{};
    /* 0x40 */ u64 _40{};
    /* 0x48 */ u64 _48{};
    /* 0x50 */ u64 _50{};
    /// Attack direction type passed to the attack-with-direction routines; bit 0 is the normal
    /// attack and higher bits request extra behaviour.
    /* 0x58 */ u32 mAttackType{1};
    /* 0x60 */ uking::act::IgnoreSmallHitDamageCallback mDamageCallback;
    /// Set once an attack AS has been started, so subsequent attacks use the continuation type.
    /* 0x88 */ bool mIsAttackStarted{};
    /// Whether the rod direction is corrected when the attack AS is played.
    /* 0x89 */ bool mIsRodDirHosei{};
};
KSYS_CHECK_SIZE_NX150(AttackASController, 0x90);

}  // namespace uking::action
