#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::util {
class ResDic;
}

namespace nn::g3d {

/// Partial model of a shader option of a shading model. Only the names of its choices are exposed
/// here; the bits the option occupies in the shader keys are not modelled yet.
class ResShaderOption {
public:
    /// Returns the index of the choice with the given name, or -1 if there is none.
    s32 FindChoiceIndex(const char* name) const;

    /* 0x00 */ u8 _00[0x08];
    /// The names of the choices of the option.
    /* 0x08 */ nn::util::ResDic* mChoiceDic;
    /* 0x10 */ u8 _10[0x18];
};
KSYS_CHECK_SIZE_NX150(ResShaderOption, 0x28);

}  // namespace nn::g3d
