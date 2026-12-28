#pragma once

#include "Game/Actor/AI/aiAssassinBossRootBase.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class AssassinBossFirstRoot : public AssassinBossRootBase {
    SEAD_RTTI_OVERRIDE(AssassinBossFirstRoot, AssassinBossRootBase)
public:
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x24
        bool mShouldForceWarpAvoid{};
        // 0x25
        bool mIsReactionTriggered{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallback, 0x28);

    explicit AssassinBossFirstRoot(const InitArg& arg);
    ~AssassinBossFirstRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool shouldForceWarpAvoid() override;
    void changeToForceWarpAvoid() override;

protected:
    DamageCallback mDamageCallback;
    // Tracks the requested mode of TgtBarrier, not whether the body was found.
    bool mBarrierActive{};
};
KSYS_CHECK_SIZE_NX150(AssassinBossFirstRoot, 0x2e0);

}  // namespace uking::ai
