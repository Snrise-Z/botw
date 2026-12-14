#pragma once

#include <prim/seadEnum.h>

#include "aal/Curve.h"

namespace aal {

class UnitDistanceCurveReader;

/// A sound attenuation curve defined by a start/end value and a unit distance.
class UnitDistanceCurve : public Curve {
public:
    /// The interpolation type used between the curve's values.
    // clang-format off
    // The enum text is stringized verbatim, so the separators must not have spaces.
    SEAD_ENUM(CurveType, Log,Linear)
    // clang-format on
};

}  // namespace aal
