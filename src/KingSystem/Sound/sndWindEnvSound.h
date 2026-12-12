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

private:
    /// Shared default parameters, also read back by the sound update code.
    struct DefaultParam {
        f32 mRotSpeedX;   // 0x00
        f32 mRotSpeedY;   // 0x04
        f32 mRotSpeedZ;   // 0x08
        f32 mMaxValue;    // 0x0c
        f32 mMinValue;    // 0x10
        f32 mAngle[3];    // 0x14
        f32 mDistMin[3];  // 0x20
        f32 mDistMax[3];  // 0x2c
    };
    static DefaultParam sDefaultParam;

    sead::Vector3f mRotation;                // 0x08
    sead::Vector3f mChannelOffset[3];        // 0x14
    s32 mChannelRotation[3];                 // 0x38
    f32 mChannelVolume[3];                   // 0x44
    f32 mChannelPitch[3];                    // 0x50
    xlink2::HandleSLink mChannelHandles[3];  // 0x60
    f32 mRotSpeedX;                          // 0x90
    f32 mRotSpeedY;                          // 0x94
    s32 mChannelAngle[3];                    // 0x98
    f32 mChannelDistMin[3];                  // 0xa4
    f32 mRotSpeedZ;                          // 0xb0
    f32 mChannelDistMax[3];                  // 0xb4
    u32 mChannelRotOffset[3];                // 0xc0
    f32 mValue;                              // 0xcc
    u16 mFlags;                              // 0xd0
};
KSYS_CHECK_SIZE_NX150(WindEnvSound, 0xd8);

}  // namespace ksys::snd
