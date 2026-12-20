#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class UnarmedAttack : public ActionEx {
    SEAD_RTTI_OVERRIDE(UnarmedAttack, ActionEx)
public:
    explicit UnarmedAttack(const InitArg& arg);
    ~UnarmedAttack() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual u32 getAttackType();

    // 0x20: state used by the attack sensor and body setup (0x50 bytes).
    u8 _20[0x50];
    // 0x70: reduces small hits to a token amount of damage while the attack is active.
    uking::act::IgnoreSmallHitDamageCallback mIgnoreSmallHitDamageCallback;
};

}  // namespace uking::action
