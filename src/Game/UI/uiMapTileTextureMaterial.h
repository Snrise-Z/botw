#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiMaterialTextureMap.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Layout of the part of nn::ui2d::Material that the map tile texture code uses. The SDK
/// header does not expose the material's texture map.
class MapTileTextureMaterial {
public:
    u8 _0[0x18];                      // 0x00
    MaterialTextureMap* mTextureMap;  // 0x18
};
KSYS_CHECK_SIZE_NX150(MapTileTextureMaterial, 0x20);

}  // namespace uking::ui
