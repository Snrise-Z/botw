#pragma once

#include <basis/seadTypes.h>
#include "aal/FxParamSetter.h"

namespace sead {
class XmlDocument;
}  // namespace sead

namespace aal {

/// Parameter setter for an I3DL2 reverb FX.
class FxReverbI3DL2ExpParamSetter : public FxParamSetter {
public:
    FxReverbI3DL2ExpParamSetter();

    void resetImpl_() override;
    void setupByXmlDocument(sead::XmlDocument* doc) override;
    void save() override;
    void load() override;

    void setRoom(s32 index, f32 value);
    void setRoomHf(s32 value);
    void setDecayTime(f32 value);
    void setReverb(s32 value);
    void setEarlyReflectionFeedbackMaybe(f32 value);

private:
    u8 _10[0x38];  // 0x10
};
static_assert(sizeof(FxReverbI3DL2ExpParamSetter) == 0x48,
              "aal::FxReverbI3DL2ExpParamSetter size mismatch");

}  // namespace aal
