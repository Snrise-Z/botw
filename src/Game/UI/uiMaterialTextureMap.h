#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The texture entry of an nn::ui2d::Material texture map that the map tile code replaces
/// when a map tile texture finishes loading.
class MaterialTextureMap {
public:
    u8 _0[8];        // 0x00
    void* mTexture;  // 0x08
};
KSYS_CHECK_SIZE_NX150(MaterialTextureMap, 0x10);

}  // namespace uking::ui
