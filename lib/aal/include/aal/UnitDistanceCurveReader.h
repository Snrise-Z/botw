#pragma once

#include <basis/seadTypes.h>

#include "aal/UnitDistanceCurve.h"

namespace aal {

/// Reads the parameters of a unit distance curve from a serialized data blob.
class UnitDistanceCurveReader {
public:
    UnitDistanceCurveReader(const void* data);

    /// Returns whether the reader holds a valid data blob.
    bool isValid() const { return mData != nullptr; }

    UnitDistanceCurve::CurveType getCurveType() const;
    f32 getStartValue() const;
    f32 getEndValue() const;
    f32 getHoldDistance() const;
    f32 getUnitDistance() const;
    f32 getDecayRatio() const;
    f32 getCullingStartDistance() const;

private:
    struct Data {
        u32 magic;                               // 0x00
        u16 version;                             // 0x04
        u16 revision;                            // 0x06
        UnitDistanceCurve::CurveType curveType;  // 0x08
        f32 startValue;                          // 0x0c
        f32 endValue;                            // 0x10
        f32 holdDistance;                        // 0x14
        f32 unitDistance;                        // 0x18
        f32 decayRatio;                          // 0x1c
        f32 cullingStartDistance;                // 0x20
    };

    const void* mData;  // 0x00
};
static_assert(sizeof(UnitDistanceCurveReader) == 0x8, "aal::UnitDistanceCurveReader size mismatch");

}  // namespace aal
