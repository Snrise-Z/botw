#pragma once

#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

/// The shading model a material selects together with the static shader option it requests.
struct ResMaterialShaderKey {
    nn::util::BinPtrToString mShadingModelName;  // 0x00
    nn::util::BinPtrToString mStaticOption;      // 0x08
};

}  // namespace nn::g3d
