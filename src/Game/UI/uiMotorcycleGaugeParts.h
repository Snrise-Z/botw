#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiMotorcycleGaugePart.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The Master Cycle Zero gauge as used by the pause menu and the energy meter screen.
class MotorcycleGaugeParts : public MotorcycleGaugePart {
public:
    MotorcycleGaugeParts();

    void setString(const sead::SafeString& str);
};
KSYS_CHECK_SIZE_NX150(MotorcycleGaugeParts, 0xb8);

}  // namespace uking::ui
