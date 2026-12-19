#pragma once

#include <nn/ui2d/ui2d_ControlSrc.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {
class MainScreenTempMeterPart;
class StaminaGaugePart;
}  // namespace uking::ui

namespace eui {

class LayoutEx;

/// A control that draws a gauge whose fill is traced over time.
class TraceGaugeControl : public ControlBase {
public:
    TraceGaugeControl();
    TraceGaugeControl(const TraceGaugeControl& other, LayoutEx* layout, sead::Heap* heap);
    ~TraceGaugeControl() override;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(ControlBase)

    void initialize(const nn::ui2d::ControlSrc& src, LayoutEx* layout);
    void Update(f32 dt) override;

    void setGaugeValue(f32 value);
    void setTracingSpeed(f32 speed);
    void setTracingFraction(f32 fraction);
    void setTracingValue(f32 value);

    /// Enables or disables the tracing animation.
    void setTracingEnabled(bool enabled) { mTracingEnabled = enabled; }
    /// @return whether the tracing animation is enabled.
    bool isTracingEnabled() const { return mTracingEnabled; }

private:
    friend class uking::ui::MainScreenTempMeterPart;
    friend class uking::ui::StaminaGaugePart;

    /// Drives the gauge and trace animators to match the current gauge and tracing values.
    void applyAnimation_();

    Animator* mAnimatorGauge;       // 0x28
    Animator* mAnimatorTrace;       // 0x30
    Animator* mAnimatorTraceColor;  // 0x38
    Animator* mAnimatorShortage;    // 0x40
    f32 mGaugeValue;                // 0x48
    f32 mPrevGaugeValue;            // 0x4c
    f32 mTracingValue;              // 0x50
    f32 mTracingSpeed;              // 0x54
    f32 mTracingFraction;           // 0x58
    /// Gauge value at or below which the shortage animation shows its "low" pose.
    f32 mLowGaugeThreshold;  // 0x5c
    /// Gauge value at or below which the shortage animation shows its "empty" pose.
    f32 mEmptyGaugeThreshold;  // 0x60
    f32 mTracingWaitTimer;     // 0x64
    f32 mTracingWait;          // 0x68
    /// Whether the tracing value advances over time instead of jumping to the gauge value.
    bool mTracingEnabled;  // 0x6c
};
KSYS_CHECK_SIZE_NX150(TraceGaugeControl, 0x70);

}  // namespace eui
