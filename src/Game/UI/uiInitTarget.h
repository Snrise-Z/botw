#pragma once

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Unidentified object whose flag at 0x28 is reset when the UI manager starts.
/// Only the layout used by uking::ui::Manager::init is declared so far.
class UiInitTarget {
public:
    u8 _00[0x28];
    bool mFlag;  // 0x28
};

/// Instance of the object at 0x710261eae8.
extern UiInitTarget* sUiInitTarget;

}  // namespace uking::ui
