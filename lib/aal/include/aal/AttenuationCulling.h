#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

class Curve;
class SpeakerBalanceUnifierArea;

/// Applies the culling gain of an attenuator when a sound source is outside the audible area.
class AttenuationCulling {
public:
    /// Returns the culling gain for @a distance using this culling's curve (@a curve may be
    /// null).
    f32 calcCullingGain(f32 distance, Curve* curve) const;

    /// Returns the culling gain for @a distance using @a curve.
    static f32 calcCullingGainByCurve(f32 distance, Curve* curve);

private:
    friend class SpeakerBalanceUnifierArea;

    /* 0x00 */ u8 _0[0x60];
    /* 0x60 */ bool mPriorityDownEnabled;
    /* 0x61 */ u8 _61[0x07];
};
KSYS_CHECK_SIZE_NX150(AttenuationCulling, 0x68);

}  // namespace aal
