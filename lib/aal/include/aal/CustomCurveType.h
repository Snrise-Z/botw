#pragma once

#include <prim/seadEnum.h>

namespace aal {

/// Interpolation type of a custom curve segment.
SEAD_ENUM(CustomCurveType, Linear, Exp, Log, Sin, Cos, Const)

}  // namespace aal
