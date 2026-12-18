#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace uking::ui {

/// One variant of a button guide: the icon frame to show and the message id to display.
struct ButtonGuide {
    s32 frame;
    sead::SafeString message;
};

}  // namespace uking::ui
