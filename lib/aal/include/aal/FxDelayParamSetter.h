#pragma once

#include <basis/seadTypes.h>
#include "aal/FxParamSetter.h"

namespace sead {
class XmlDocument;
}  // namespace sead

namespace aal {

/// Parameter setter for a delay FX.
class FxDelayParamSetter : public FxParamSetter {
public:
    SEAD_RTTI_OVERRIDE(FxDelayParamSetter, FxParamSetter)

    FxDelayParamSetter();

    void resetImpl_() override;
    void setupByXmlDocument(sead::XmlDocument* doc) override;
    void save() override;
    void load() override;

    void setDelay(f32 value);
    void setFeedback(f32 value);
    void setLpf(f32 value);
    void setOutGain(f32 gain, f32 fade_time);

private:
    friend class FxDelay;

    enum ModifiedBit { Delay, Feedback, OutGain, Lpf };

    /// Delay time in seconds.
    f32 mDelay;  // 0x0c
    /// Feedback gain of the delay line.
    f32 mFeedback;  // 0x10
    /// Output gain of the delayed signal.
    f32 mOutGain;  // 0x14
    /// Fade time used when the output gain changes.
    f32 mFadeTime;  // 0x18
    /// Low-pass filter coefficient of the delay input.
    f32 mLpf;  // 0x1c
};
static_assert(sizeof(FxDelayParamSetter) == 0x20, "aal::FxDelayParamSetter size mismatch");

}  // namespace aal
