#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AirOctaBurnReaction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AirOctaBurnReaction, ksys::act::ai::Ai)
public:
    explicit AirOctaBurnReaction(const InitArg& arg);
    ~AirOctaBurnReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    enum class BurnState : s32 { Single, Attached, Disconnected };

    // static_param at offset 0x38
    const float* mDisconnectTime_s{};
    // static_param at offset 0x40
    const float* mDisconnectRandTime_s{};
    // static_param at offset 0x48
    const float* mSingleBurnTime_s{};
    // static_param at offset 0x50
    const float* mChangeRandTime_s{};
    // aitree_variable at offset 0x58
    void* mAirOctaDataMgr_a{};

    /* 0x60 */ BurnState mBurnState = BurnState::Single;
    /* 0x64 */ f32 mElapsedTime{};
    /* 0x68 */ f32 mChangeDelay{};
    /* 0x6c */ f32 mDisconnectDelay{};
};
KSYS_CHECK_SIZE_NX150(AirOctaBurnReaction, 0x70);

}  // namespace uking::ai
