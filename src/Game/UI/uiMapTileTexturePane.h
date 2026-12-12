#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Layout of the part of nn::ui2d::Pane that the map tile texture code uses. The SDK header
/// keeps the pane's alpha private.
class MapTileTexturePane {
public:
    u8 _0[0x59];  // 0x00
    u8 mAlpha;    // 0x59
};
KSYS_CHECK_SIZE_NX150(MapTileTexturePane, 0x5a);

}  // namespace uking::ui
