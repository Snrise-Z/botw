#pragma once

#include "KingSystem/System/UI/uiScreenBaseEx.h"

namespace uking::ui {

/// Base class of the game's UI screens. Not decompiled yet; only declared here so that the
/// screens can derive from it.
class ScreenEx : public ksys::ui::ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenEx, ksys::ui::ScreenBaseEx)
};

}  // namespace uking::ui
