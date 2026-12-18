#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class IceMakerBlock : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(IceMakerBlock, ksys::act::ai::Ai)
public:
    /// Only lets hits from damage sources with the tags that may break the block through, and
    /// turns them into the reaction that shatters the block.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;
    };

    explicit IceMakerBlock(const InitArg& arg);
    ~IceMakerBlock() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    /* 0x38 */ DamageCallback mDamageCallback;
    // static_param at offset 0x60
    const float* mSubRigidStartOffset_s{};
    // static_param at offset 0x68
    const float* mSubRigidEndOffset_s{};
    // static_param at offset 0x70
    const float* mSubRigidExOffset_s{};
};

}  // namespace uking::ai
