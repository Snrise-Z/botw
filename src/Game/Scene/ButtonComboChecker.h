#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Controller;
}

namespace uking {

/// Counts repetitions of a button combination within a frame window.
class ButtonComboChecker {
public:
    ButtonComboChecker();
    virtual ~ButtonComboChecker();

    void setupPadCombo(sead::Controller* controller, u32 mask, u8 count, u8 frame_limit);
    void resetPadCombo();
    void updatePadComboCounter();
    bool isPadComboComplete() const;

private:
    sead::Controller* mController = nullptr;
    u32 mComboMask = 0xffffffff;
    u32 mTriggeredButtons = 0;
    u32 mFrameLimit = 0;
    u32 mElapsedFrames = 0;
    u8 mComboCount = 0;
    u8 mRequiredCount = 0;
};
KSYS_CHECK_SIZE_NX150(ButtonComboChecker, 0x28);

}  // namespace uking
