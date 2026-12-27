#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// Wind environmental sound. Three channels (high/middle/low) are emitted through xlink.
class WindEnvSound {
public:
    WindEnvSound();
    virtual ~WindEnvSound();

    void reset();
    void stop();

private:
    void resetChannel(s32 index);
    void updateChannels(xlink2::UserInstanceSLink* user, bool resources_ready);

    /// The channels orbit the listener. Both azimuth and distance vary sinusoidally.
    struct DefaultParam {
        f32 mOrbitSpeed;
        f32 mAngleModSpeed;
        f32 mRadiusModSpeed;
        f32 mMaxWindStep;
        f32 mMinWindStep;
        f32 mAngleAmplitude[3];
        f32 mBaseRadius[3];
        f32 mRadiusAmplitude[3];
    };
    static f32 sMinWindSpeed;
    static DefaultParam sDefaultParam;

    u32 mOrbitAngle;                         // 0x08
    u32 mAnglePhase;                         // 0x0c
    u32 mRadiusPhase;                        // 0x10
    sead::Vector3f mChannelPositions[3];     // 0x14
    u32 mChannelRotation[3];                 // 0x38
    f32 mRelativeRadius[3];                  // 0x44
    f32 mRadius[3];                          // 0x50
    xlink2::HandleSLink mChannelHandles[3];  // 0x60
    f32 mOrbitSpeed;                         // 0x90
    f32 mAngleModSpeed;                      // 0x94
    u32 mAngleAmplitude[3];                  // 0x98
    f32 mBaseRadius[3];                      // 0xa4
    f32 mRadiusModSpeed;                     // 0xb0
    f32 mRadiusAmplitude[3];                 // 0xb4
    u32 mChannelRotOffset[3];                // 0xc0
    f32 mWindSpeed;                          // 0xcc
    u16 mFlags;                              // 0xd0
};
KSYS_CHECK_SIZE_NX150(WindEnvSound, 0xd8);

}  // namespace ksys::snd
