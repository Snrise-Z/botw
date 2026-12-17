#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::chm {

class IElementMgr;
class Object;

class World : public sead::hostio::Node {
public:
    struct InitArg {
        InitArg();

        int mMaxObjects;           // 0x0
        int mMaxElementInstances;  // 0x4
        sead::SafeString mName;    // 0x8
        IElementMgr* mElementMgr;  // 0x18
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x20);

    virtual ~World();

    static World* create(const InitArg& arg, sead::Heap* heap);
    static void destroy(World* world);

    /// Returns whether the given object (any chemical object-like instance, e.g. a Chemical or
    /// a chm::Object) belongs to this world.
    bool isInWorld(const void* object) const;

    u32 getElementHeapSize() const { return mElementHeapSize; }
    void setElementHeapSize(u32 size) { mElementHeapSize = size; }

    u8 getLightningStrikeFlag() const { return mLightningStrikeFlag; }
    Object* getLightningStrikeTarget() const { return mLightningStrikeTarget; }

private:
    sead::CriticalSection mCriticalSection;   // 0x08
    sead::CriticalSection mCriticalSection2;  // 0x48
    sead::CriticalSection mCriticalSection3;  // 0x88
    u8 _c8[8];                                // 0xc8
    const void* mConfig;                      // 0xd0
    sead::PtrArrayImpl mArray0xd8;            // 0xd8
    sead::PtrArrayImpl mArray0xe8;            // 0xe8
    sead::PtrArrayImpl mArray0xf8;            // 0xf8
    sead::PtrArrayImpl mArray0x108;           // 0x108
    sead::Buffer<void*> mBuffer0x118;         // 0x118
    u32 _128;                                 // 0x128
    u32 _12c;                                 // 0x12c
    sead::Buffer<void*> mBuffer0x130;         // 0x130
    u64 _140;                                 // 0x140
    sead::Buffer<void*> mBuffer0x148;         // 0x148
    u8 _158[0x18];                            // 0x158
    u8 _170[0x28];                            // 0x170
    u8 mLightningStrikeFlag;                  // 0x198
    u8 _199[7];                               // 0x199
    u8 _1a0[0x10];                            // 0x1a0
    Object* mLightningStrikeTarget;           // 0x1b0
    u8 _1b8[0xd4];                            // 0x1b8
    u32 mElementHeapSize;                     // 0x28c
};

/// Processes the elements the world has queued for emission.
void elementEmitMaybe(World* world);

}  // namespace ksys::chm
