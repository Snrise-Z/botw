#pragma once

#include <basis/seadTypes.h>

namespace nn::g3d {
class ResMaterial;
}

namespace ksys::gfx {

/// Returns the index of the shader parameter named @a name in @a material, or -1 if the material
/// has no shader parameter with that name.
s32 findResMaterialShaderParamIndex(const nn::g3d::ResMaterial* material, const char* name);

}  // namespace ksys::gfx
