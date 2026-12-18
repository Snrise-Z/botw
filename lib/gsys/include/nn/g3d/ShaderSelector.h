#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_Types.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class ResShaderProgram;
class ShadingModelObj;

/// Partial model of the selector that looks up the shader program of a shading model from a set of
/// variation names and values. Only the interface gsys uses is declared here.
class ShaderSelector {
public:
    /// Clears the dynamic shader key of the selector.
    void ClearDynamicKey();
    /// Sets the choice of the dynamic shader option with the given index in the dynamic key.
    void WriteDynamicKey(s32 option_index, s32 choice_index);
    /// Resolves the shader program that matches the current dynamic key.
    void UpdateVariation(nn::gfx::Device* device);

    /* 0x00 */ const ShadingModelObj* mShadingModelObj;
    /// The word arrays of the dynamic keys the choices of the dynamic options are written into.
    /* 0x08 */ u32* mDynamicKey[2];
    /* 0x18 */ u8 _18[0x20 - 0x18];
    /// The shader program that matches the dynamic key, or null if there is none.
    /* 0x20 */ const ResShaderProgram* mResult;
    /* 0x28 */ u8 _28[0x30 - 0x28];
};
KSYS_CHECK_SIZE_NX150(ShaderSelector, 0x30);

}  // namespace nn::g3d
