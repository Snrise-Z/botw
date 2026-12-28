#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SystemHide : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SystemHide, ksys::act::ai::Action)
public:
    explicit SystemHide(const InitArg& arg);
    ~SystemHide() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual bool shouldHide() const;

    // static_param at offset 0x20
    const bool* mIsOnAttention_s{};
    // static_param at offset 0x28
    sead::SafeString mASName_s{};
    // 0x38
    /// Value of the actor's hide-related flag (0xe90) that was saved in enter_ and is restored
    /// in leave_.
    u32 mSavedActorFlag{-1u};
    // 0x3c
    /// Whether a rigid body of the actor was removed from the physics world.
    bool mBodyRemoved{};
    // 0x3d
    /// Whether the chemical was enabled before disablePhysicsAndChemical turned it off.
    bool mChemicalWasEnabled{};
};
KSYS_CHECK_SIZE_NX150(SystemHide, 0x40);

}  // namespace uking::action
