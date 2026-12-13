#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace nn::vfx {
class Resource;
}

namespace ksys::eft {

/// The SDK's `nn::vfx::System` is only an opaque byte buffer in this tree, so this view exposes the
/// resource table that the effect manager reads, with its real offset.
struct VfxSystemLayout {
    /* 0x0000 */ u8 _0[0x90];
    /* 0x0090 */ nn::vfx::Resource** mResources;
    /* 0x0098 */ u8 _98[0x1870 - 0x98];
    /* 0x1870 */ sead::Heap* mEffectModelHeap;
};

}  // namespace ksys::eft
