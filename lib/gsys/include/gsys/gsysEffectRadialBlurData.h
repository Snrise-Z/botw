#pragma once

#include <basis/seadTypes.h>

namespace gsys {

/// One radial blur placement. The first 0x74 bytes are copied verbatim into the radial blur
/// object; mEnabled selects whether the placement is used at all.
struct EffectRadialBlurData {
    /* 0x00 */ u32 mType;
    /* 0x04 */ u32 mGroup;
    /* 0x08 */ u32 mPriority;
    /* 0x0c */ u8 mParams[0x68];
    /* 0x74 */ u32 mVisibility;
    /* 0x78 */ bool mEnabled;
};
static_assert(sizeof(EffectRadialBlurData) == 0x7c, "EffectRadialBlurData size mismatch");

}  // namespace gsys
