#pragma once

#include <basis/seadTypes.h>
#include <xlink2/xlink2ResourceAccessorSLink.h>

namespace aal {

/// Fades a value towards a target over time.
class TimedFader {
public:
    TimedFader(f32 value, FadeCurveType curve_type, f32 fade_time);
    virtual ~TimedFader() = default;

private:
    f32 mValue;                // 0x08
    f32 mTargetValue;          // 0x0c
    f32 mStartValue;           // 0x10
    f32 _14;                   // 0x14
    f32 mFadeTime;             // 0x18
    f32 _1c;                   // 0x1c
    FadeCurveType mCurveType;  // 0x20
    f32 mRate;                 // 0x24
};
static_assert(sizeof(TimedFader) == 0x28, "aal::TimedFader size mismatch");

/// A fader that moves a value towards a target at a constant rate.
class SimpleTimedFader {
public:
    SimpleTimedFader(f32 value);
    virtual ~SimpleTimedFader() = default;

    void setValueImmediate(f32 value);
    void calc();
    void moveTo(f32 target, f32 fade_time);
    void moveToTargetByStep(f32 target, f32 step);
    f32 toCurvedValue(FadeCurveType curve_type, f32 value);

private:
    f32 mValue;        // 0x08
    f32 mStartValue;   // 0x0c
    f32 mTargetValue;  // 0x10
    f32 mRate;         // 0x14
};
static_assert(sizeof(SimpleTimedFader) == 0x18, "aal::SimpleTimedFader size mismatch");

}  // namespace aal
