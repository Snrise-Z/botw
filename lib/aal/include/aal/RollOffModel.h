#pragma once

#include <prim/seadEnum.h>

namespace aal {

/// The distance attenuation model a roll-off curve follows.
// clang-format off
// The enum text is stringized verbatim, so the separators must not have spaces.
SEAD_ENUM(RollOffModel,None,Inverse,Linear,Exp)
// clang-format on

}  // namespace aal
