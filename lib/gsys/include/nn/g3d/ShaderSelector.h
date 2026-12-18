#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class ShadingModelObj;

/// Partial model of the selector that looks up the shader program of a shading model from a set of
/// variation names and values. Only the shading model object it selects in is named here.
class ShaderSelector {
public:
    /* 0x00 */ const ShadingModelObj* mShadingModelObj;
    /* 0x08 */ u8 _08[0x30 - 0x08];
};
KSYS_CHECK_SIZE_NX150(ShaderSelector, 0x30);

}  // namespace nn::g3d
