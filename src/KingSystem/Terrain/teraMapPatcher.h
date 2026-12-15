#pragma once

#include <basis/seadTypes.h>
#include <common/aglTextureData.h>
#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <container/seadRingBuffer.h>
#include <math/seadBoundBox.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include "KingSystem/Terrain/teraMapPatcherParam.h"
#include "KingSystem/Terrain/teraObjPool.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::tera {

// Not decompiled yet.
bool createTexture(agl::TextureData* texture, sead::Heap* heap, u32 alignment,
                   agl::TextureFormat format, u32 width, u32 height, u32 mipLevels,
                   agl::TextureAttribute attribute, bool cpuWriteable);
agl::TextureFormat chooseTextureFormat(const PatchTarget& target);

/// Manages the height patches the terrain is built from.
class MapPatcher {
public:
    /// A single patch job. Jobs are queued by update() and consumed by the terrain renderer.
    struct Job {
        sead::BoundBox2f mBounds;  // 0x00
        /// Data the patch is painted from.
        void* mData;  // 0x10
        /// Blend weight; callers queue a single-precision fade factor here.
        u64 mWeight;  // 0x18
        /// Height/amplitude scale; callers queue a single-precision value here.
        u64 mHeight;  // 0x20
        /// Object that requested the patch.
        void* mOwner;  // 0x28
    };
    KSYS_CHECK_SIZE_NX150(Job, 0x30);

    /// A patch: a ring buffer of the jobs queued for it.
    class Patch : public sead::RingBuffer<Job> {
    public:
        /// Reserves the next free job slot. Returns null if the buffer is full.
        Job* allocJob() {
            if (size() >= capacity())
                return nullptr;
            return unsafeGet(mSize++);
        }
    };

    bool create(const MapPatcherParam& param);
    bool update(s32 index, const sead::BoundBox2f& bounds, void* data, u64 weight, u64 height,
                void* owner);

private:
    // Not decompiled yet.
    void release();

    // Unused region: only the constructor touches it (it clears all of it).
    u8 _0[0x20];  // 0x000

    // Links this patcher into the pool that owns it. The destructor only unregisters a patcher
    // that is still linked, and MapPatcher::release() / setOwner() walk it through the pool.
    sead::ListNode mListNode;  // 0x020

    // Pool the patcher is currently registered with; null while unowned. Set by setOwner().
    void* mOwner;  // 0x030

    ObjPool mObjPool;  // 0x038
    // Update state; the job-update step is a state machine driven by this value.
    s32 mState;                  // 0x060
    PatchTarget mTarget;         // 0x064
    agl::TextureData mTextureA;  // 0x068
    agl::TextureData mTextureB;  // 0x190
    sead::BoundBox2f mBounds;    // 0x2b8
    // Only touched by the constructor/destructor, which reset all four floats to 1.0; no other
    // code reads it yet, so its exact meaning is unknown.
    u8 _2c8[0x10];                         // 0x2c8
    sead::Buffer<Patch> mPatches[2];       // 0x2d8
    sead::Buffer<Patch>* mCurrentPatches;  // 0x2f8
    sead::Buffer<Patch>* mOtherPatches;    // 0x300
    // Consumes the queued patch jobs; bound to the owning patch pool when the patcher is created.
    sead::AnyDelegate2<void*, void*> mJobCallback;  // 0x308
    sead::BitFlag<u32> mFlags;                      // 0x328
};
KSYS_CHECK_SIZE_NX150(MapPatcher, 0x330);

}  // namespace ksys::tera
