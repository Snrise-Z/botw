#pragma once

#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The pause menu's info screen. Not decompiled yet; only the parts that the heart gauge part
/// needs are declared here.
class ScreenPauseMenuInfo : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenPauseMenuInfo, ScreenEx)

public:
    ScreenPauseMenuInfo();
    ~ScreenPauseMenuInfo() override;

    /// @return the frame of the pause menu's heart gauge pinch animation.
    f32 getHeartGaugePinchAnimFrame();
};

}  // namespace uking::ui
