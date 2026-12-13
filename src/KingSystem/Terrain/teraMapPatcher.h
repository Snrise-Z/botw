#pragma once

#include <basis/seadTypes.h>
#include <common/aglTextureData.h>
#include <container/seadBuffer.h>
#include <container/seadRingBuffer.h>
#include <math/seadBoundBox.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Terrain/teraObjPool.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::tera {

/// Identifies the thing a MapPatcher patches.
struct PatchTarget {
    u16 type;     // 0x00
    u16 subType;  // 0x02
};

/// Describes the patches a MapPatcher manages.
struct MapPatcherParam {
    sead::Heap* heap;     // 0x00
    PatchTarget target;   // 0x08
    u32 _0c;              // 0x0c
    void* _10;            // 0x10
    u32 widthA;           // 0x18
    u32 heightA;          // 0x1c
    u32 depthA;           // 0x20
    u32 _24;              // 0x24
    void* _28;            // 0x28
    u32 widthB;           // 0x30
    u32 heightB;          // 0x34
    u32 depthB;           // 0x38
    u32 _3c;              // 0x3c
    s32 numPatches;       // 0x40
    s32 maxJobsPerPatch;  // 0x44
};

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
        void* _10;                 // 0x10
        u64 _18;                   // 0x18
        u64 _20;                   // 0x20
        void* _28;                 // 0x28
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
    bool update(s32 index, const sead::BoundBox2f& bounds, void* data, u64 value, u64 value2,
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
