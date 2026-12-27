#pragma once

#include <basis/seadTypes.h>
#include <xlink2/xlink2ResourceAccessorSLink.h>

namespace aal {

/// Fades a value towards a target over time.
class TimedFader {
public:
    TimedFader(f32 value, FadeCurveType curve_type, f32 curve_scale);
    virtual ~TimedFader() = default;

    void setValueImmediate(f32 value);
    void calc();
    void moveTo(f32 target, f32 fade_time);

    f32 getValue() const { return mValue; }
    f32 getTargetValue() const { return mTargetValue; }
    void setCurveType(FadeCurveType curve_type) { mCurveType = curve_type; }

private:
    f32 toLinearValue_(f32 value) const;
    f32 toCurvedValue_(f32 value) const;
    void calcNextValue_();

    f32 mValue;                // 0x08
    f32 mTargetValue;          // 0x0c
    f32 mLinearValue;          // 0x10
    f32 mNextLinearValue;      // 0x14
    f32 mTargetLinearValue;    // 0x18
    f32 mRate;                 // 0x1c
    FadeCurveType mCurveType;  // 0x20
    f32 mCurveScale;           // 0x24
};
static_assert(sizeof(TimedFader) == 0x28, "aal::TimedFader size mismatch");

}  // namespace aal
