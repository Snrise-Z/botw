#pragma once

#include <gfx/seadProjection.h>
#include <math/seadVector.h>
#include "Game/UI/uiMotorcycleGaugeParts.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
class LookAtCamera;
}  // namespace sead

namespace nn::ui2d {
class Pane;
}

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The screen that shows the Master Cycle Zero's energy gauge.
class ScreenEnergyMeterDLC : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenEnergyMeterDLC, ScreenEx)

public:
    ScreenEnergyMeterDLC();
    ~ScreenEnergyMeterDLC() override;

    void initializeImpl(sead::Heap* heap) override;
    void onOpenStart() override;
    void onUpdate() override;

    bool isEnableControl() const override;

    const char* getLayoutName_() const override;

    /// Projects the motorcycle's gauge onto the screen and moves the gauge pane there.
    /// @return false if the motorcycle is behind the camera and the gauge must be hidden.
    bool calcMotorcycleGaugeScreenPos(sead::Vector2f* out);

    /// Stores the gauge animation frames in the motorcycle manager so that the next screen open
    /// can restore them.
    void syncMotorcycleMgrGaugeValues();

private:
    /// Phases of the gauge's show/hide sequence.
    enum class State : u8 {
        Idle = 0,
        WaitBeforeReverse = 1,
        WaitDemoOutStart = 2,
        WaitAfterDemoOutStart = 3,
        WaitEnergyIncreased = 4,
        WaitBeforeForward = 5,
        WaitDemoOutEnd = 6,
        StartMoveOut = 7,
        MoveOut = 8,
        WaitResetEnd = 9,
        WaitResetStart = 10,
        WaitBeforeSecondMoveOut = 11,
        WaitSecondMoveOut = 12,
        WaitEnergyIncreasedSecond = 13,
        WaitReset = 14,
    };

    /// Shows or hides the gauge pane depending on the main screen and the current phase.
    void updateGaugePane();

    State mState = State::Idle;                 // 0x3610
    MotorcycleGaugeParts mGauge;                // 0x3618
    nn::ui2d::Pane* mGaugePane = nullptr;       // 0x36d0
    u8 mStateTimer = 0;                         // 0x36d8
    sead::Vector2f mGaugePos;                   // 0x36dc
    eui::Animator* mDungeonAnimator = nullptr;  // 0x36e8
    sead::LookAtCamera* mCamera = nullptr;      // 0x36f0
    sead::PerspectiveProjection mProjection;    // 0x36f8
    sead::Vector2f mHalfSize;                   // 0x37b8
};
KSYS_CHECK_SIZE_NX150(ScreenEnergyMeterDLC, 0x37c0);

}  // namespace uking::ui
