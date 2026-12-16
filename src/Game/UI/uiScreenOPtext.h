#pragma once

#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

/// The "OP text" screen, which shows a single text whose look is selected by
/// ScreenOPtext::setTextType. The event system selects the type through a movie event.
class ScreenOPtext : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenOPtext, ScreenEx)

public:
    /// Selects which of the screen's text types is shown.
    virtual void setTextType(int text_type);
};

}  // namespace uking::ui
