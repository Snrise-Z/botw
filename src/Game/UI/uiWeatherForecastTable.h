#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiWeatherForecastValue.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Table of forecast icon frames, one entry per weather type.
struct WeatherForecastTable {
    u32 _0;                               // 0x00
    u32 mVersion;                         // 0x04
    s32 mCount;                           // 0x08
    u32 _c;                               // 0x0c
    const WeatherForecastValue* mValues;  // 0x10
};
KSYS_CHECK_SIZE_NX150(WeatherForecastTable, 0x18);

}  // namespace uking::ui
