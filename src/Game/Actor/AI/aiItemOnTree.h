#pragma once

#include "Game/Actor/AI/aiItemRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys {
class Message;
}

namespace uking::ai {

class ItemOnTree : public ItemRoot {
    SEAD_RTTI_OVERRIDE(ItemOnTree, ItemRoot)
public:
    explicit ItemOnTree(const InitArg& arg);
    ~ItemOnTree() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Switches the item to the state it should be in when its AI starts: "normal" while it is
    /// still attached to the tree, "broken off" otherwise.
    void changeToInitialState() override;
    /// Switches the item to the "normal" child AI, attached to the tree.
    void changeToNormal() override;
    /// Switches the item to the "もげる" (break off) child AI, detaching it from the tree.
    virtual void changeToBreakOff();

protected:
    bool handleMessage_(const ksys::Message& message) override;

    // static_param at offset 0x50
    const int* mFallPowerMin_s{};
    // static_param at offset 0x58
    const int* mFallPowerMax_s{};
    // static_param at offset 0x60
    const int* mFallOddsMin_s{};
    // static_param at offset 0x68
    const int* mFallOddsMax_s{};
    // static_param at offset 0x70
    const float* mFallIntervalRange_s{};
    // static_param at offset 0x78
    const float* mFallCheckSpeedTh_s{};
    // static_param at offset 0x80
    sead::SafeString mAttOnTree_s{};
    // static_param at offset 0x90
    sead::SafeString mAttOnGround_s{};

    /// 8 bytes no function in the game reads or writes; the constructor only zero-initialises them.
    // 0xa0
    u64 _a0{};
    /// Power of the hit last reported to the item; it scales the odds of the item falling.
    // 0xa8
    s32 mHitPower{};
    /// Counts towards @a mFallInterval until the item falls off the tree.
    // 0xac
    f32 mFallTimer{};
    /// Randomised time the item has to wait before it falls off the tree.
    // 0xb0
    f32 mFallInterval{};
    /// Set when a hit message carrying a new power was received.
    // 0xb4
    bool mHasNewHitPower{};
    /// Whether the item has decided to fall off the tree and is counting towards @a mFallInterval.
    // 0xb5
    bool mIsFalling{};
};
KSYS_CHECK_SIZE_NX150(ItemOnTree, 0xb8);

}  // namespace uking::ai
