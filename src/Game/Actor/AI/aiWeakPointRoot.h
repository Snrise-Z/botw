#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class WeakPointRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WeakPointRoot, ksys::act::ai::Ai)
public:
    /// The damage callback the AI registers with its damage manager. It modifies the reaction
    /// flags of the damage information and clears the damage if a ray cast from the attacker to
    /// the hit position hits something other than the actor's main body.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        // NON_MATCHING: pure codegen differences (merged wide vector copies, scaled operand order)
        void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;

        /// Copied from the "IsShowCriticalEffect" parameter when the AI is entered.
        /* 0x24 */ bool mIsShowCriticalEffect = false;
        /// Copied from the actor's damage parameter (`mWeakPointNoUIFlag`) when the AI is entered.
        /* 0x25 */ bool mWeakPointNoUIFlag = false;
        /* 0x26 */ u8 _26[4]{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallback, 0x30);

    explicit WeakPointRoot(const InitArg& arg);
    ~WeakPointRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mOwnerDamage_s{};
    // static_param at offset 0x40
    const bool* mIsBreakable_s{};
    // static_param at offset 0x48
    const bool* mIsSyncDamage_s{};
    // static_param at offset 0x50
    const bool* mIsShowCriticalEffect_s{};
    // static_param at offset 0x58
    const bool* mIsNoReaction_s{};
};

}  // namespace uking::ai
