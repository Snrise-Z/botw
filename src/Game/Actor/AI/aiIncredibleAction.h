#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class IncredibleAction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(IncredibleAction, ksys::act::ai::Ai)
public:
    /// Cancels the impulse of incoming hits except while the incredible action animation plays.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        ~DamageCallback() override;

        void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;

        // 0x28
        ksys::act::BaseProcLink mLink;
        // 0x38
        bool mIsApplyImpulse{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallback, 0x40);

    explicit IncredibleAction(const InitArg& arg);
    ~IncredibleAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const bool* mIsInvincible_s{};
    // static_param at offset 0x40
    const bool* mIsUnmoving_s{};
    // static_param at offset 0x48
    const bool* mIsNoCollide_s{};
    // static_param at offset 0x50
    const bool* mIsUseIncredibleActionDCCallback_s{};

    // 0x58
    DamageCallback mDamageCallback;
};

}  // namespace uking::ai
