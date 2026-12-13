#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Selects how the controller input is mapped to the game's control modes.
class ControllerCalcModeSelector {
public:
    ControllerCalcModeSelector();
    virtual ~ControllerCalcModeSelector();

private:
    u8 _8 = 0;   // 0x08
    u8 _9[0x7];  // 0x09
};
KSYS_CHECK_SIZE_NX150(ControllerCalcModeSelector, 0x10);

}  // namespace uking
