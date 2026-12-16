#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class HangedLamp : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HangedLamp, ksys::act::ai::Ai)
public:
    /// Cancels the damage of hits that do not come from an actor with the tag that may ignite the
    /// lamp.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;
    };

    explicit HangedLamp(const InitArg& arg);
    ~HangedLamp() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /* 0x38 */ DamageCallback mDamageCallback;
    // static_param at offset 0x60
    const bool* mDisableImpulseByArrow_s{};
};
KSYS_CHECK_SIZE_NX150(HangedLamp, 0x68);

}  // namespace uking::ai
