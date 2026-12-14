#pragma once

#include <prim/seadSafeString.h>

#include "aal/Curve.h"

namespace aal {

/// Attenuation curve that decays over the distance to the listener.
class UnitDistanceCurve : public Curve {
    SEAD_RTTI_OVERRIDE(UnitDistanceCurve, Curve)
public:
    struct CurveType {
        enum Type : s32 {
            Log = 0,
            Linear = 1,
        };

        static const char* text_(s32 type);
    };

    explicit UnitDistanceCurve(const sead::SafeString& name);

    f32 interpolate(f32 param) const override;

    f32 getCullingStartDistance() const override;

    const CurveType::Type& getCurveType() const { return mCurveType; }
    f32 getStartValue() const { return mStartValue; }
    f32 getEndValue() const { return mEndValue; }
    f32 getHoldDistance() const { return mHoldDistance; }
    f32 getUnitDistance() const { return mUnitDistance; }
    f32 getDecayRatio() const { return mDecayRatio; }

private:
    CurveType::Type mCurveType;  // 0x68
    f32 mStartValue;             // 0x6c
    f32 mEndValue;               // 0x70
    f32 mHoldDistance;           // 0x74
    f32 mUnitDistance;           // 0x78
    f32 mDecayRatio;             // 0x7c
    f32 mCullingStartDistance;   // 0x80
    u8 _84[4];                   // 0x84
};

}  // namespace aal
