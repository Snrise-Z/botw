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
    FxDelayParamSetter();

    void resetImpl_() override;
    void setupByXmlDocument(sead::XmlDocument* doc) override;
    void save() override;
    void load() override;

    void setDelay(f32 value);
    void setFeedback(f32 value);
    void setLpf(f32 value);
    void setOutGain(f32 gain, f32 value);

private:
    f32 mDelay;     // 0x0c
    f32 mFeedback;  // 0x10
    f32 _14;        // 0x14
    f32 mLpf;       // 0x18
    f32 mOutGain;   // 0x1c
};
static_assert(sizeof(FxDelayParamSetter) == 0x20, "aal::FxDelayParamSetter size mismatch");

}  // namespace aal
