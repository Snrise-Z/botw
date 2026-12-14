#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Maps a weather type to the frame the forecast icon animation should be stopped at.
struct WeatherForecastValue {
    u8 weather_type;  // 0x00
    f32 frame;        // 0x04
};
KSYS_CHECK_SIZE_NX150(WeatherForecastValue, 0x8);

}  // namespace uking::ui
