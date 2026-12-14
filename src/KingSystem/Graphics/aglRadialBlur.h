#pragma once

#include <basis/seadTypes.h>

namespace agl::fx {

/// Partial model of the radial blur effect. Only the fields that gsys fills in are declared; the
/// effect itself is owned by agl.
class RadialBlur {
public:
    /// Parameters of one radial blur.
    struct Element {
        /* 0x00 */ u32 mType;
        /* 0x04 */ u32 mGroup;
        /* 0x08 */ u32 mPriority;
        /* 0x0c */ u8 mParams[0x68];
    };
    static_assert(sizeof(Element) == 0x74, "RadialBlur::Element size mismatch");

    virtual ~RadialBlur();

    // NOTE: the members are declared here because gsys fills the effect directly.
    /* 0x08 */ s32 mVisibilityNum;
    /* 0x10 */ u32* mVisibility;
    /* 0x18 */ s32 mNum;
    /* 0x20 */ Element* mElements;
    /* 0x28 */ u32 mFlags;
    /* 0x2c */ Element mInlineElement;
    /* 0xa0 */ s32 mUsedNum;
};

}  // namespace agl::fx
