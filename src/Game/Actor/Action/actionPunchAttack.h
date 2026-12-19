#pragma once

#include "Game/Actor/Action/actionActionWithAS.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PunchAttack : public ActionWithAS {
    SEAD_RTTI_OVERRIDE(PunchAttack, ActionWithAS)
public:
    explicit PunchAttack(const InitArg& arg);
    ~PunchAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x30
    const int* mAttackIntensity_s{};
    // static_param at offset 0x38
    const bool* mIsGuardPierce_s{};
    // static_param at offset 0x40
    const bool* mIsForceGuardBreak_s{};
    // static_param at offset 0x48
    const bool* mIsIniviciblePierce_s{};
    // static_param at offset 0x50
    const bool* mIsImpulseLarge_s{};
    // static_param at offset 0x58
    const bool* mIsHeavy_s{};
    // static_param at offset 0x60
    const bool* mIsHammer_s{};
    // static_param at offset 0x68
    sead::SafeString mASName_s{};
    // static_param at offset 0x78
    sead::SafeString mAtkBodyName1_s{};
    // static_param at offset 0x88
    sead::SafeString mAtkBodyName2_s{};
    // static_param at offset 0x98
    sead::SafeString mAtkBodyName3_s{};
    // 0xa8
    uking::act::IgnoreSmallHitDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(PunchAttack, 0xd0);

/// Adds @a attack's attack bodies to the world and configures its attack sensor from the action's
/// static parameters and the attack event name(s) in @a as_name.
/// The body (0x710022424c) has not been decompiled yet; only its signature is known.
void activateAttackSensorFromParams(PunchAttack* attack, const sead::SafeString& as_name);

}  // namespace uking::action
