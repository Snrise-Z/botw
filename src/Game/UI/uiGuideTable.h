#pragma once

#include <basis/seadTypes.h>

#include "Game/UI/uiButtonGuide.h"

namespace uking::ui {

/// A set of button guide variants and the number of variants that are actually available.
struct GuideTable {
    s32 count;
    const ButtonGuide* guides;
};

}  // namespace uking::ui
