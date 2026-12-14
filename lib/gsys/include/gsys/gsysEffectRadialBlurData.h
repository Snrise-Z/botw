#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Graphics/aglFxRadialBlur.h"

namespace gsys {

/// One radial blur placement: the blur parameters it was configured with.
struct EffectRadialBlurData {
    /* 0x00 */ agl::fx::RadialBlur::BlurParameter mParam;
    /* 0x74 */ u32 mFlags = 0;
    /* 0x78 */ u8 _78[4];
};
static_assert(sizeof(EffectRadialBlurData) == 0x7c, "EffectRadialBlurData size mismatch");

}  // namespace gsys
