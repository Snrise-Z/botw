#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The values displayed when describing a food item's cooking effect.
struct CookEffectDisplayInfo {
    s32 effect_id{-1};     // 0x00
    s32 effect_level{};    // 0x04
    s32 value{};           // 0x08: health recovered, in quarter hearts
    s32 quarter_hearts{};  // 0x0c
    s32 _10{};             // 0x10
    f32 effect_time{};     // 0x14
    s32 sell_price{};      // 0x18
};
KSYS_CHECK_SIZE_NX150(CookEffectDisplayInfo, 0x1c);

}  // namespace uking::ui
