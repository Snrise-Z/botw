#pragma once

#include "Game/Actor/System/actRearmingAttentionBinder.h"
#include "Game/Actor/actActorLink.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// AI of the equipment stands the player can display weapons on. The stand can be in one of five
/// states: "待機" (empty), "飾る" (the player is putting a weapon on the stand), "飾り生成" (the
/// displayed weapon is being spawned), "飾り待機" (a weapon is displayed) and "飾りゲット" (the
/// player is taking the displayed weapon back).
class EquipStand : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EquipStand, ksys::act::ai::Ai)
public:
    explicit EquipStand(const InitArg& arg);
    ~EquipStand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Forgets the display request, the payload the attention binder copied from the message and
    /// the actor that message referred to.
    void clearAttentionState() {
        mIsDisplayRequested = false;
        mAttentionBinder.mReceived = false;
        mAttentionBinder.mLink.reset();
        // The original routes this call through the vtable, so call it through a pointer.
        (&mAttentionBinder)->resetPayload();
    }

    /* 0x38 */ uking::act::RearmingAttentionBinder mAttentionBinder;
    // static_param at offset 0x78
    sead::SafeString mDisplayAttKey_s{};
    // static_param at offset 0x88
    sead::SafeString mTakeOutAttKey_s{};
    // map_unit_param at offset 0x98
    const int* mEquipStandSlot_m{};
    // aitree_variable at offset 0xa0
    void* mEquipDisplayChild_a{};
    /// Set while the player is asking to put a weapon on the stand; checked by calc_() in "待機".
    /* 0xa8 */ bool mIsDisplayRequested{};
    /// The actor displayed on the stand. Published as the "EquipDisplayChild" AI tree variable
    /// while this AI is active and deleted again when it is destroyed.
    /* 0xb0 */ uking::ActorLink mDisplayChildLink;
};
KSYS_CHECK_SIZE_NX150(EquipStand, 0xc8);

}  // namespace uking::ai
