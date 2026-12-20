#pragma once

#include "Game/Actor/actActorPhysicsState.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class HideHover : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(HideHover, ksys::act::ai::Action)
public:
    explicit HideHover(const InitArg& arg);
    ~HideHover() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mTimer_s{};
    // static_param at offset 0x28
    const bool* mIsKeepLifeGage_s{};
    // static_param at offset 0x30
    const bool* mIsChangeable_s{};
    // static_param at offset 0x38
    sead::SafeString mEffectName_s{};
    // The time left before the action finishes, in frames.
    f32 mTimer = 0.0f;    // 0x48
    eft::Effect mEffect;  // 0x50
    // Physics/targeting state saved by disableActorPhysicsAndTargeting.
    uking::act::ActorPhysicsState mPhysicsState;  // 0x70
    /// Whether the effect emission should be skipped on the next calc.
    bool mSkipEffectEmit = false;  // 0x7c
    /// Whether the effect has already been emitted.
    bool mEffectEmitted = false;  // 0x7d
};
KSYS_CHECK_SIZE_NX150(HideHover, 0x80);

}  // namespace uking::action
