#pragma once

#include <basis/seadTypes.h>
#include "aal/FxParamSetter.h"

namespace sead {
class XmlDocument;
}  // namespace sead

namespace aal {

class FxReverbI3DL2;

/// Parameter setter for an I3DL2 reverb FX.
class FxReverbI3DL2ExpParamSetter : public FxParamSetter {
public:
    SEAD_RTTI_OVERRIDE(FxReverbI3DL2ExpParamSetter, FxParamSetter)

    FxReverbI3DL2ExpParamSetter();

    void resetImpl_() override;
    void setupByXmlDocument(sead::XmlDocument* doc) override;
    void save() override;
    void load() override;

    void setRoom(s32 room, f32 fade_time);
    void setRoomHf(s32 value);
    void setDecayTime(f32 value);
    void setReverb(s32 value);
    void setEarlyReflectionFeedback(f32 value);

private:
    friend class FxReverbI3DL2;

    enum ModifiedBit {
        Room,
        RoomHf,
        DecayTime,
        DecayHfRatio,
        Reflections,
        ReflectionsDelay,
        Reverb,
        ReverbDelay,
        Diffusion,
        Density,
        HfReference,
        EarlyReflectionDelay,
        EarlyReflectionFeedback,
    };

    /// Room level in millibels.
    s32 mRoom;  // 0x0c
    /// Room high frequency level in millibels.
    s32 mRoomHf;  // 0x10
    /// Decay time in seconds.
    f32 mDecayTime;  // 0x14
    /// Decay time at high frequencies, relative to mDecayTime.
    f32 mDecayHfRatio;  // 0x18
    /// Reflections level in millibels.
    s32 mReflections;  // 0x1c
    /// Reflections delay in seconds.
    f32 mReflectionsDelay;  // 0x20
    /// Late reverb level in millibels.
    s32 mReverb;  // 0x24
    /// Late reverb delay in seconds.
    f32 mReverbDelay;  // 0x28
    /// Diffusion, as a percentage.
    f32 mDiffusion;  // 0x2c
    /// Density, as a percentage.
    f32 mDensity;  // 0x30
    /// High frequency reference in Hz.
    f32 mHfReference;  // 0x34
    /// Fade time used when the room level changes.
    f32 mRoomFadeTime;  // 0x38
    /// Early reflection delay in seconds.
    f32 mEarlyReflectionDelay;  // 0x3c
    /// Early reflection feedback.
    f32 mEarlyReflectionFeedback;  // 0x40
};
static_assert(sizeof(FxReverbI3DL2ExpParamSetter) == 0x48,
              "aal::FxReverbI3DL2ExpParamSetter size mismatch");

}  // namespace aal
