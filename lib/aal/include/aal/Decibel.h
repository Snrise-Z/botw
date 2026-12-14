#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Conversions between a linear volume and its decibel representation.
class Decibel {
public:
    static f32 toVolume(f32 decibel);
    static f32 toDecibel(f32 volume);
    static f32 toDecibelTable(f32 value);
    static f32 toVolumeTable(f32 value);
};

}  // namespace aal
