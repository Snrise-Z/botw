#pragma once

#include <basis/seadTypes.h>

namespace ksys::eft {

/// The SDK's `nn::vfx::Resource` is only an opaque byte buffer in this tree, so this view exposes
/// the validity flag that the effect manager reads, with its real offset.
struct VfxResourceLayout {
    /* 0x0000 */ u8 _0[9];
    /* 0x0009 */ bool mIsValid;
};

}  // namespace ksys::eft
