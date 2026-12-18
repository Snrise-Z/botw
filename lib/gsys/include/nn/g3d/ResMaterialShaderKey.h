#pragma once

#include <nn/util/util_BinTypes.h>

namespace nn::util {
class ResDic;
}

namespace nn::g3d {

/// The shader a material selects together with the static shader options it requests.
struct ResMaterialShaderKey {
    nn::util::BinPtrToString mShadingModelName;  // 0x00
    nn::util::BinPtrToString mStaticOption;      // 0x08
    u8 _10[0x20];                                // 0x10
    /// The values of the shader options the material sets, addressed by the index of the option's
    /// entry in mShaderOptionDic.
    nn::util::BinString** mShaderOptionValues;  // 0x30
    /// The names of the shader options the material sets.
    nn::util::ResDic* mShaderOptionDic;  // 0x38
};

}  // namespace nn::g3d
