#pragma once

#include "KingSystem/System/UI/euiScreen.h"

namespace ksys::ui {

class ScreenBase : public eui::Screen {
    SEAD_RTTI_OVERRIDE(ScreenBase, eui::Screen)

public:
    ScreenBase();
};

}  // namespace ksys::ui
