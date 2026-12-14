#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

/// The shading model a material selects, together with the static shader option it requests.
struct ResMaterialShaderKey {
    nn::util::BinPtrToString mShadingModelName;  // 0x00
    nn::util::BinPtrToString mStaticOption;      // 0x08
};

/// Partial model of a g3d material resource. Only the members used by gsys are exposed here.
class ResMaterial {
public:
    /* 0x00 */ u8 _00[0x28];
    /* 0x28 */ ResMaterialShaderKey* mShaderKey;
};

}  // namespace nn::g3d
