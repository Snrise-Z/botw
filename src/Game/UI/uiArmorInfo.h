#pragma once

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The stats of a piece of armour, as read from the actor info data.
struct ArmorInfo {
    int defence{};      // 0x00
    int bonus_id{-1};   // 0x04
    int bonus_level{};  // 0x08
    int star_num{};     // 0x0c
    int effect{-1};     // 0x10
};
KSYS_CHECK_SIZE_NX150(ArmorInfo, 0x14);

}  // namespace uking::ui
