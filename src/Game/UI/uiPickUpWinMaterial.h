#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/ui2dTexMap.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Material;
}

namespace uking::ui {

/// Layout of the part of nn::ui2d::Material that holds the material's texture map. The
/// NintendoSDK header does not expose the material's texture map.
class PickUpWinMaterial {
public:
    u8 _0[0x18];
    nn::ui2d::TexMap* mTexMap;  // 0x18
};
KSYS_CHECK_SIZE_NX150(PickUpWinMaterial, 0x20);

inline nn::ui2d::TexMap*& materialTexMap(nn::ui2d::Material* material) {
    return reinterpret_cast<PickUpWinMaterial*>(material)->mTexMap;
}

}  // namespace uking::ui
