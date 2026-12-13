#pragma once

#include <basis/seadTypes.h>

namespace nn::vfx {
class Resource;
}

namespace ksys::eft {

/// The SDK's `nn::vfx::System` is only an opaque byte buffer in this tree, so this view exposes the
/// resource table that the effect manager reads, with its real offset.
struct VfxSystemLayout {
    /* 0x0000 */ u8 _0[0x90];
    /* 0x0090 */ nn::vfx::Resource** mResources;
};

}  // namespace ksys::eft
