#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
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

f32 getUiStaminaMax();

/// The main stamina wheel. Besides the gauge itself it owns the demo state that plays when the
/// player's maximum stamina changes (a spirit orb is collected or a stamina upgrade is removed).
class MainStaminaGaugePart : public StaminaGaugePart {
    SEAD_RTTI_OVERRIDE(MainStaminaGaugePart, StaminaGaugePart)

public:
    MainStaminaGaugePart() = default;

    void init(sead::Heap* heap, eui::LayoutEx* layout) override;
    s32 getCapturePaneCount() const override;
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
    /// @return whether the delay after reaching full stamina is still running.
    bool isTimerActive();

private:
    eui::Animator* mBornAnim = nullptr;                   // 0xb8
    eui::Animator* mDeadAnim = nullptr;                   // 0xc0
    DurationTimer mFullTimer{1.0f};                       // 0xc8
    sead::Vector2f mDemoStartPos = sead::Vector2f::zero;  // 0xe0
    s32 mDemoStep = 4;                                    // 0xe8
    sead::DelegateR<MainStaminaGaugePart, bool> mUpDemoDelegate{
        this, &MainStaminaGaugePart::stateMaxStaminaUpDemo};  // 0xf0
    sead::DelegateR<MainStaminaGaugePart, bool> mDownDemoDelegate{
        this, &MainStaminaGaugePart::stateMaxStaminaDownDemo};  // 0x110
};
KSYS_CHECK_SIZE_NX150(MainStaminaGaugePart, 0x130);

}  // namespace uking::ui
