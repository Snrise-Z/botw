#pragma once

#include <basis/seadTypes.h>
#include <prim/seadDelegate.h>

#include "Game/UI/uiStaminaGaugePart.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The main stamina wheel. Besides the gauge itself it owns the demo state that plays when the
/// player's maximum stamina changes (a spirit orb is collected or a stamina upgrade is removed).
class MainStaminaGaugePart : public StaminaGaugePart {
    SEAD_RTTI_OVERRIDE(MainStaminaGaugePart, StaminaGaugePart)

public:
    MainStaminaGaugePart() = default;

    void init(sead::Heap* heap, eui::LayoutEx* layout) override;
    void onUpdateHook() override;
    void onOpenHook() override;
    f32 getValue() const override;
    f32 getMaxValue() const override;
    f32 getGaugeRange() const override;
    f32 calcSizeAnimRate(f32 max_value) const override;
    bool shouldShow() const override;

    /// Steps the "maximum stamina increased" demo and returns whether it has finished.
    bool stateMaxStaminaUpDemo();
    /// Steps the "maximum stamina decreased" demo and returns whether it has finished.
    bool stateMaxStaminaDownDemo();
    /// @return whether the demo timer is still running.
    bool isTimerActive();

private:
    /// The layout and animators of the demo that plays while the gauge grows.
    eui::LayoutEx* mDemoLayout = nullptr;     // 0xb8
    eui::Animator* mDemoAnimator = nullptr;   // 0xc0
    eui::Animator* mDemoAnimator2 = nullptr;  // 0xc8
    u64 _d0 = 0;                              // 0xd0
    /// The demo's frame timer, in seconds.
    f32 mDemoTimer = 1.0f;  // 0xd8
    bool _dc = false;       // 0xdc
    u8 _dd[3];              // 0xdd
    u64 _e0 = 0;            // 0xe0
    /// The step the demo is currently at.
    s32 mDemoStep = 4;  // 0xe8
    u32 _ec = 0;        // 0xec
    sead::DelegateR<MainStaminaGaugePart, bool> mUpDemoDelegate{
        this, &MainStaminaGaugePart::stateMaxStaminaUpDemo};  // 0xf0
    sead::DelegateR<MainStaminaGaugePart, bool> mDownDemoDelegate{
        this, &MainStaminaGaugePart::stateMaxStaminaDownDemo};  // 0x110
};
KSYS_CHECK_SIZE_NX150(MainStaminaGaugePart, 0x130);

}  // namespace uking::ui
