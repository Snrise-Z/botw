#pragma once

#include <basis/seadTypes.h>

namespace agl::fx {

/// The radial blur post effect.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the fields and interface the decompiled callers need.
class RadialBlur {
public:
    /// The parameters of one blur.
    struct BlurParameter {
        BlurParameter();

        /* 0x00 */ u32 mType;
        /* 0x04 */ u32 mGroup;
        /* 0x08 */ u32 mPriority;
        /* 0x0c */ u8 mParams[0x68];
    };
    static_assert(sizeof(BlurParameter) == 0x74, "RadialBlur::BlurParameter size mismatch");

    virtual ~RadialBlur();

    void calc();

    // NOTE: the members are declared here because gsys fills the effect directly.
    /* 0x08 */ s32 mVisibilityNum;
    /* 0x10 */ u32* mVisibility;
    /* 0x18 */ s32 mNum;
    /* 0x20 */ BlurParameter* mElements;
    /* 0x28 */ u32 mFlags;
    /* 0x2c */ BlurParameter mInlineElement;
    /* 0xa0 */ s32 mUsedNum;
};

}  // namespace agl::fx
