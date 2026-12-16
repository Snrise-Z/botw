#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace sead {
class Heap;
}

namespace gsys {

/// The shared buffer that model draw objects write their per-frame data into.
///
/// Only the accessors used by gsys::ModelDrawObjStream are modelled so far.
class ModelWorkBuffer {
    SEAD_SINGLETON_DISPOSER(ModelWorkBuffer)

public:
    /// Returns a reference to the write cursor of the buffer slot at `index`.
    void*& getBufferPtr(s32 index);

    /// Returns the number of bytes that are still free in the buffer slot at `index`.
    u32 getFreeSize(s32 index) const;

    /// Rounds the write cursor of the buffer slot at `index` up to `alignment` bytes.
    void roundUpBuffer(s32 index, u32 alignment);
};

}  // namespace gsys
