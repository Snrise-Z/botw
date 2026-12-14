#pragma once

#include <basis/seadTypes.h>
#include <common/aglTextureData.h>
#include <container/seadBuffer.h>
#include <container/seadRingBuffer.h>
#include <math/seadBoundBox.h>
#include <prim/seadBitFlag.h>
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

    u8 _0[0x38];  // 0x000

    ObjPool mObjPool;                      // 0x038
    s32 _60;                               // 0x060
    PatchTarget mTarget;                   // 0x064
    agl::TextureData mTextureA;            // 0x068
    agl::TextureData mTextureB;            // 0x190
    sead::BoundBox2f mBounds;              // 0x2b8
    u8 _2c8[0x10];                         // 0x2c8
    sead::Buffer<Patch> mPatches[2];       // 0x2d8
    sead::Buffer<Patch>* mCurrentPatches;  // 0x2f8
    sead::Buffer<Patch>* mOtherPatches;    // 0x300
    u8 _308[0x20];                         // 0x308
    sead::BitFlag<u32> mFlags;             // 0x328
};
KSYS_CHECK_SIZE_NX150(MapPatcher, 0x330);

}  // namespace ksys::tera
