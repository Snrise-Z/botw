#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Graphics/aglFxRadialBlur.h"

namespace gsys {

/// One radial blur placement: the blur parameters plus the view visibility mask used to decide
/// which views the blur is enabled in.
struct EffectRadialBlurData {
    /* 0x00 */ agl::fx::RadialBlur::BlurParameter mBlurParameter;
    /* 0x74 */ u32 mVisibility = 0;
    /* 0x78 */ bool mEnabled;
};
static_assert(sizeof(EffectRadialBlurData) == 0x7c, "EffectRadialBlurData size mismatch");

}  // namespace gsys
