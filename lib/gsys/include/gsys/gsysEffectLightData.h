#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>

namespace gsys {

/// One light placement: the colours the light emits and the parameters it is set up with.
///
/// Only the parts used by the placement manager are modelled so far.
struct EffectLightData {
    /* 0x00 */ sead::Color4f mDiffuseColor;
    /* 0x10 */ sead::Color4f mSpecularColor;
    /* 0x20 */ u8 _20[0x1c];
    /* 0x3c */ u32 mFlags = 0;
    /* 0x40 */ u8 _40[0x18];
};
static_assert(sizeof(EffectLightData) == 0x58, "EffectLightData size mismatch");

}  // namespace gsys
