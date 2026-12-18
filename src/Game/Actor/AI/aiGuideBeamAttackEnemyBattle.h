#pragma once

#include <math/seadVector.h>

#include "Game/Actor/AI/aiBreathAttackEnemyBattle.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "Game/Actor/actGuardianAimBeamState.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::ai {

class GuideBeamAttackEnemyBattle : public BreathAttackEnemyBattle {
    SEAD_RTTI_OVERRIDE(GuideBeamAttackEnemyBattle, BreathAttackEnemyBattle)
public:
    explicit GuideBeamAttackEnemyBattle(const InitArg& arg);
    ~GuideBeamAttackEnemyBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    const sead::Vector3f& getTargetPos() override;
    void changeToAttack() override;
    void prepareAttack() override;
    bool isChangeable() const override;

    virtual s32 getNoAttackTimeMaybe();

protected:
    /// Restarts the aiming effect pointed to by @a mAimEffectName_s after killing the previous one.
    void restartEffectXlink();

    /// Casts a ray from the beam bone, or from the actor's position if no node name is set or no
    /// such bone exists, towards @a pos raised by the target Y offset. Updates the aiming state
    /// with the hit position if the ray hits anything, and with @a pos otherwise.
    void raycastBeamFromBone(const sead::Vector3f& pos);

    // static_param at offset 0xb0
    const float* mFluctuationRange_s{};
    // static_param at offset 0xb8
    const float* mFluctuationSpan_s{};
    // static_param at offset 0xc0
    const float* mTargetOffsetY_s{};
    // static_param at offset 0xc8
    sead::SafeString mNodeName_s{};
    // static_param at offset 0xd8
    const bool* mIsValidGuide_s{};
    // static_param at offset 0xe0
    const bool* mIsIgnoreSmallHit_s{};
    // static_param at offset 0xe8
    const bool* mIsChangeable_s{};
    // static_param at offset 0xf0
    sead::SafeString mAimEffectName_s{};
    // 0x100
    uking::act::GuardianAimBeamState mAimBeamState;
    // 0x1f8
    uking::act::IgnoreSmallHitDamageCallback mIgnoreSmallHitDamageCallback;
    // 0x220
    sead::Vector3f mTargetPos{0.0f, 0.0f, 0.0f};
    // 0x230
    eft::Effect mEffect{};
};
KSYS_CHECK_SIZE_NX150(GuideBeamAttackEnemyBattle, 0x250);

}  // namespace uking::ai
