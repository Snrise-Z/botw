#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/System/GameController.h"

namespace uking::ui {

/// The controller that handles the touch screen and the sticks for the UI.
/// Only the parts used by already decompiled code are declared here.
class TouchController : public GameController {
    SEAD_RTTI_OVERRIDE(TouchController, GameController)

public:
    TouchController();
    ~TouchController() override;

    /// Sets the stick threshold at which UI input treats the stick as crossed.
    void setStickCrossThreshold(f32 threshold);

private:
    // 0x1fc: the rest of the class has not been decompiled yet.
    u8 _1fc[0x4b8 - 0x1fc];

public:
    f32 mStickDeadZone;        // 0x4b8
    f32 mStickCrossThreshold;  // 0x4bc
};

}  // namespace uking::ui
