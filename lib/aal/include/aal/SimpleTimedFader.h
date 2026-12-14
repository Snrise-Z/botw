#pragma once

#include <basis/seadTypes.h>
#include <xlink2/xlink2ResourceAccessorSLink.h>

namespace aal {

/// A fader that moves a value towards a target at a constant rate.
class SimpleTimedFader {
public:
    SimpleTimedFader(f32 value);
    virtual ~SimpleTimedFader() = default;

    void setValueImmediate(f32 value);
    void calc();
    void moveTo(f32 target, f32 fade_time);
    void moveToTargetByStep(f32 target, f32 step);
    static f32 toCurvedValue(FadeCurveType curve_type, f32 value);

    f32 getValue() const { return mValue; }
    f32 getTargetValue() const { return mTargetValue; }

private:
    f32 mValue;        // 0x08
    f32 mNextValue;    // 0x0c
    f32 mTargetValue;  // 0x10
    f32 mRate;         // 0x14
};
static_assert(sizeof(SimpleTimedFader) == 0x18, "aal::SimpleTimedFader size mismatch");

}  // namespace aal
