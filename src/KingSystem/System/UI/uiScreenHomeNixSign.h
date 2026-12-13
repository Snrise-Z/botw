#pragma once

#include "KingSystem/System/UI/uiScreenBaseEx.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {

class ScreenHomeNixSign : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenHomeNixSign, ScreenBaseEx)

public:
    ScreenHomeNixSign();
};
KSYS_CHECK_SIZE_NX150(ScreenHomeNixSign, 0x300);

}  // namespace ksys::ui
