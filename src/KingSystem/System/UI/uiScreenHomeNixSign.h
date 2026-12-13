#pragma once

#include "KingSystem/System/UI/uiScreenBaseEx.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {

// NON_MATCHING: the constructor installs the secondary vtables at different offsets inside the
// vtable group because the base classes do not declare their full virtual function set yet.
class ScreenHomeNixSign : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenHomeNixSign, ScreenBaseEx)

public:
    ScreenHomeNixSign();
};
KSYS_CHECK_SIZE_NX150(ScreenHomeNixSign, 0x300);

}  // namespace ksys::ui
