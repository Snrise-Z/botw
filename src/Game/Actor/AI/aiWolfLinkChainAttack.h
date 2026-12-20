#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act {
class AwarenessSource;
}

namespace uking::act {
class WolfLink;
}

namespace uking::ai {

class WolfLinkChainAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WolfLinkChainAttack, ksys::act::ai::Ai)
public:
    explicit WolfLinkChainAttack(const InitArg& arg);
    ~WolfLinkChainAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

private:
    /// Changes to the child that makes Wolf Link turn towards the current target, aiming
    /// @e lead_ratio seconds ahead of the target's movement.
    void changeToTurnToTargetChild();
    /// Picks the closest living target Wolf Link is aware of that it has not attacked yet and
    /// registers it as its enemy target. @return whether a target was found.
    bool selectNextTarget();
    /// Counts the living actors Wolf Link is currently aware of.
    s32 countAliveAwareTargets();

    // static_param at offset 0x38
    const int* mNumAttacks_s{};
    // static_param at offset 0x40
    const float* mAnimalUnitRate_s{};
    // static_param at offset 0x48
    const float* mBeginEndAnimASPlayRate_s{};
    // static_param at offset 0x50
    const float* mTurnAnimPlayRate_s{};
    // static_param at offset 0x58
    const float* mAttackAnimPlayRate_s{};
    // static_param at offset 0x60
    const float* mAttackAnimMinDistance_s{};
    // static_param at offset 0x68
    const float* mAttackDistanceOffset_s{};
    // static_param at offset 0x70
    const bool* mIsInvincible_s{};
    // static_param at offset 0x78
    const bool* mIsIncrementHitOnMiss_s{};

    /// Actor ids of the targets Wolf Link has already attacked during this chain attack.
    // 0x80
    u32 mAttackedTargetIds[10] = {~0u, ~0u, ~0u, ~0u, ~0u, ~0u, ~0u, ~0u, ~0u, ~0u};
    /// The awareness source of the target that #selectNextTarget() picked.
    // 0xa8
    ksys::act::AwarenessSource* mTargetSource{};
    /// The actor id of the target that #selectNextTarget() picked.
    // 0xb0
    u32 mTargetId = -1;
    /// The distance to the target that #selectNextTarget() picked.
    // 0xb4
    f32 mTargetDistance{};
    /// Whether the target that #selectNextTarget() picked had already been attacked.
    // 0xb8
    bool mTargetWasAttacked{};
    // 0xb9
    u8 _b9[7];
    /// Whether one of the current attack's hits has connected with the target.
    // 0xc0
    bool mAttackHit{};
    // 0xc1
    u8 _c1[3];
    /// Number of attacks started during this chain attack.
    // 0xc4
    s32 mAttackCount{};
    /// The Wolf Link actor that owns this AI.
    // 0xc8
    uking::act::WolfLink* mWolfLink{};
};
KSYS_CHECK_SIZE_NX150(WolfLinkChainAttack, 0xd0);

}  // namespace uking::ai
