#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiPartBase.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiTraceGaugeControl.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class LayoutEx;
}

namespace uking::ui {

/// The temperature meter (hot/cold gauge) shown on the main screen and in the pause menu.
class MainScreenTempMeterPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit MainScreenTempMeterPart(eui::LayoutEx* owner);
    ~MainScreenTempMeterPart() override;

    virtual void init();
    virtual void update();

    void onOpenStart() override;
    void onCloseStart() override;

    /// Stores the gauge controls and sets whether their fill should be traced over time.
    void initGaugePanes(eui::TraceGaugeControl* hot_gauge, eui::TraceGaugeControl* cold_gauge,
                        bool tracing_enabled);

    /// Requests a temperature and the animation used to move the cursor towards it.
    void setTemperature(f32 temperature, s32 state);
    /// Requests new heat and cold resistance values.
    void setHeatColdResist(f32 heat_resist, f32 cold_resist);
    /// Requests heat and cold resistance values derived from the given armour levels.
    void setHeatColdResistFromLevels(s32 heat_level, s32 cold_level);

private:
    void applyTemperature(f32 temperature, bool immediate);
    void applyHeatColdResist(f32 heat_resist, f32 cold_resist, bool immediate);
    void applyPlayerState(s32 state, bool immediate);
    void applyHotColdIndicator(s32 indicator, bool immediate);

    eui::Animator* mPosAnimator = nullptr;         // 0x130
    eui::Animator* mCursorOffAnimator = nullptr;   // 0x138
    eui::Animator* mFireAnimator = nullptr;        // 0x140
    eui::Animator* mFireOutAnimator = nullptr;     // 0x148
    eui::Animator* mIceAnimator = nullptr;         // 0x150
    eui::Animator* mIceOutAnimator = nullptr;      // 0x158
    eui::TraceGaugeControl* mHotGauge = nullptr;   // 0x160
    u8 mHotGaugeTraceState = 0;                    // 0x168
    f32 mHotGaugeTraceTarget = 0.0f;               // 0x16c
    eui::TraceGaugeControl* mColdGauge = nullptr;  // 0x170
    u8 mColdGaugeTraceState = 0;                   // 0x178
    f32 mColdGaugeTraceTarget = 0.0f;              // 0x17c
    /// Animation frame step for a third of the gauge's temperature range.
    f32 mGaugeFrameStep = 0.0f;            // 0x180
    f32 mHotGaugeScale = 0.0f;             // 0x184
    f32 mNormalGaugeScale = 0.0f;          // 0x188
    f32 mColdGaugeScale = 0.0f;            // 0x18c
    f32 mCursorOffHalfFrame = 0.0f;        // 0x190
    eui::LayoutEx* mHotLayout = nullptr;   // 0x198
    eui::LayoutEx* mColdLayout = nullptr;  // 0x1a0
    /// Whether tracing gauge changes over time is enabled.
    bool mGaugeTracingEnabled = false;  // 0x1a8
    f32 mTemperature = 0.0f;            // 0x1ac
    f32 mHeatResist = 0.0f;             // 0x1b0
    f32 mColdResist = 0.0f;             // 0x1b4
    s32 mPlayerState = 0;               // 0x1b8
    s32 mHotColdIndicator = 0;          // 0x1bc
    /// Direction the temperature cursor is animated in.
    s32 mGaugeState = 0;            // 0x1c0
    u8 mDirtyFlags = 0;             // 0x1c4
    f32 mPrevTemperature = 0.0f;    // 0x1c8
    f32 mPrevHeatResist = 0.0f;     // 0x1cc
    f32 mPrevColdResist = 0.0f;     // 0x1d0
    s32 mPrevPlayerState = 0;       // 0x1d4
    s32 mPrevHotColdIndicator = 0;  // 0x1d8
    s32 mPrevGaugeState = 0;        // 0x1dc
    bool mGaugeAnimActive = false;  // 0x1e0
    f32 mGaugeAnimTarget = 0.0f;    // 0x1e4
};
KSYS_CHECK_SIZE_NX150(MainScreenTempMeterPart, 0x1e8);

}  // namespace uking::ui
