#pragma once

#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>

#include "aal/Curve.h"

namespace aal {

/// Attenuation curve that decays over the distance to the listener.
class UnitDistanceCurve : public Curve {
    SEAD_RTTI_OVERRIDE(UnitDistanceCurve, Curve)
public:
    /// The interpolation type used between the curve's values.
    // clang-format off
    // The enum text is stringized verbatim, so the separators must not have spaces.
    SEAD_ENUM(CurveType, Log,Linear)
    // clang-format on

    explicit UnitDistanceCurve(const sead::SafeString& name);

    f32 interpolate(f32 param) const override;

    f32 getCullingStartDistance() const override;

    const CurveType& getCurveType() const { return mCurveType; }
    f32 getStartValue() const { return mStartValue; }
    f32 getEndValue() const { return mEndValue; }
    f32 getHoldDistance() const { return mHoldDistance; }
    f32 getUnitDistance() const { return mUnitDistance; }
    f32 getDecayRatio() const { return mDecayRatio; }

private:
    CurveType mCurveType;       // 0x68
    f32 mStartValue;            // 0x6c
    f32 mEndValue;              // 0x70
    f32 mHoldDistance;          // 0x74
    f32 mUnitDistance;          // 0x78
    f32 mDecayRatio;            // 0x7c
    f32 mCullingStartDistance;  // 0x80
    u8 _84[4];                  // 0x84
};

}  // namespace aal
