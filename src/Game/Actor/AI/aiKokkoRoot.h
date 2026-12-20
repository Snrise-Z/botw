#pragma once

#include <prim/seadSafeString.h>

#include "Game/Actor/AI/aiPreyRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class KokkoRoot : public PreyRoot {
    SEAD_RTTI_OVERRIDE(KokkoRoot, PreyRoot)
public:
    /// Cancels the damage of hits whose attacker is the actor named mAvoidCountActorName.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x28
        sead::FixedSafeString<64> mAvoidCountActorName{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallback, 0x80);

    explicit KokkoRoot(const InitArg& arg);
    ~KokkoRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x208
    const int* mStartSpecialAttackCount_s{};
    // static_param at offset 0x210
    sead::SafeString mAvoidCountActorName_s{};
};

}  // namespace uking::ai
