#pragma once

#include "Game/Actor/AI/aiMessageReceiverDisableWeakPoint.h"
#include "Game/Actor/AI/aiMessageReceiverEnableWeakPoint.h"
#include "Game/Actor/AI/aiMessageReceiverWeakPointLockOnDisable.h"
#include "Game/Actor/AI/aiMessageReceiverWeakPointLockOnEnable.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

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
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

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
    void calc_() override;
    void leave_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

    /// Returns the reaction type reported by @a mgr.
    virtual s32 getDamageReactionTypeMaybe(ksys::act::IDamageManager* mgr);
    /// Returns the damage attribute stored by @a mgr, or 0 if it is not a DamageManagerBase.
    virtual s32 getDamageAttrMaybe(ksys::act::IDamageManager* mgr);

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

    /// The actor that owns this weak point; drops are taken from its parameters and its damage
    /// state and model opacity are mirrored.
    /* 0x60 */ ksys::act::BaseProcLink mOwnerActorLink;
    /* 0x70 */ DamageCallback mDamageCallback;
    /* 0xa0 */ MessageReceiverWeakPointLockOnDisable mLockOnDisableReceiver;
    /* 0xd8 */ MessageReceiverWeakPointLockOnEnable mLockOnEnableReceiver;
    /* 0x110 */ MessageReceiverDisableWeakPoint mDisableWeakPointReceiver;
    /* 0x148 */ MessageReceiverEnableWeakPoint mEnableWeakPointReceiver;
};
KSYS_CHECK_SIZE_NX150(WeakPointRoot, 0x180);

}  // namespace uking::ai
