#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyRoot, ksys::act::ai::Ai)
public:
    explicit EnemyRoot(const InitArg& arg);
    ~EnemyRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    /// The body (0x71003b58d4) has not been decompiled yet; only its signature is known.
    bool handleMessage_(const ksys::Message& message) override;

    /// Handles the actor's "Grab" message receiver: switches to the held state when the actor was
    /// grabbed while it is carried, and otherwise discards a stale grab message once the actor is
    /// no longer attached to a calc parent. When no grab message is pending and
    /// @a enable_grab_att_client is set, the "Grab" attention client is enabled.
    /// Returns whether the actor switched to the held state.
    /// The body (0x71003b5804) has not been decompiled yet; only its signature is known.
    bool updateGrab(bool enable_grab_att_client);

    // The remaining virtuals are not decompiled yet. Their order matches the original vtable
    // (slots 0x110..0x160) so that virtuals declared by derived classes keep the original slots.
    virtual void changeToInitialState();
    virtual bool shouldChangeToReaction();
    virtual bool isReacting();
    virtual void changeToReaction();
    virtual void changeToNormal();
    virtual void changeToUnderwater();
    virtual void changeToHeld();
    virtual bool isUnderwater();
    virtual void changeToAbyss();
    virtual void updateSilentKillAttClients();
    virtual bool isAttentionReceivableMaybe();

protected:
    // FIXME: remove this
    u8 pad_0x38[0x8];
    // static_param at offset 0x40
    const float* mInWaterDepth_s{};
    // static_param at offset 0x48
    const float* mOutOfWaterOffset_s{};
    // static_param at offset 0x50
    const float* mSpreadDist_s{};
    // static_param at offset 0x58
    const float* mSmallSpreadDist_s{};
    // static_param at offset 0x60
    const bool* mIgnoreHell_s{};
    // static_param at offset 0x68
    sead::SafeString mFortressTag_s{};
    // map_unit_param at offset 0x78
    const bool* mIsNearCreate_m{};
    // map_unit_param at offset 0x80
    sead::SafeString mEquipItem1_m{};
    // map_unit_param at offset 0x90
    sead::SafeString mEquipItem2_m{};
    // map_unit_param at offset 0xa0
    sead::SafeString mEquipItem3_m{};
    // map_unit_param at offset 0xb0
    sead::SafeString mEquipItem4_m{};
    // map_unit_param at offset 0xc0
    sead::SafeString mRideHorseName_m{};
    // aitree_variable at offset 0xd0
    int* mCreateDeadConditionType_a{};
    // aitree_variable at offset 0xd8
    int* mForceSealSilentKillCount_a{};
    // aitree_variable at offset 0xe0
    bool* mIsTrgChangeUnderWaterState_a{};
    // The remaining EnemyRoot members are not decompiled yet. This region only keeps the layout
    // of derived classes correct.
    /* 0xe8 */ u8 _e8[0xe0];
    /// Set by handleMessage_ when the actor is told to fall into the abyss, and cleared once the
    /// "奈落" child has run or changeToAbyss() was called.
    /* 0x1c8 */ bool mShouldChangeToAbyss = false;
    /* 0x1c9 */ u8 _1c9[0xf];
};
KSYS_CHECK_SIZE_NX150(EnemyRoot, 0x1d8);

}  // namespace uking::ai
