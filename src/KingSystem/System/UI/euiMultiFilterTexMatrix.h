#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace eui {

/// A texture coordinate matrix of a UI material. The values are the translation, rotation and
/// scale that the material applies to the texture coordinates of a texture map.
class MultiFilterTexMatrix {
public:
    f32 mTranslateX;  // 0x00
    f32 mTranslateY;  // 0x04
    f32 mRotate;      // 0x08
    f32 mScaleX;      // 0x0c
    f32 mScaleY;      // 0x10
};
KSYS_CHECK_SIZE_NX150(MultiFilterTexMatrix, 0x14);

}  // namespace eui
