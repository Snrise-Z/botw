#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"

namespace sead {
class Heap;
}
namespace al {
class ByamlIter;
}

namespace ksys::evt {

class CameraSystem {
public:
    CameraSystem(sead::Heap* heap);
    virtual ~CameraSystem();

    void init(const char* name, const al::ByamlIter& iter, ksys::res::Handle* pack_handle);

    bool invoked(void*);
    bool finishLoad();

private:
    u32 mStatus = 0;                                        // 0x08
    sead::Buffer<ksys::res::Handle> mHandles;               // 0x10
    sead::Buffer<sead::FixedSafeString<32>> mNames;         // 0x20
    s32 mNumHandles = 0;                                    // 0x30
    u8 _34[0x238 - 0x34];                                   // 0x34
    u32 _238 = 0;                                           // 0x238
    sead::Heap* mHeap = nullptr;                            // 0x240
    sead::FixedSafeString<32> mName;                        // 0x248
    sead::Matrix34f mMatrix;                                // 0x280
    void* mCamera = nullptr;                                // 0x2b0
    void* mCamera2 = nullptr;                               // 0x2b8
    void* mObject = nullptr;                                // 0x2c0
    sead::Delegate1R<CameraSystem, void*, bool> mDelegate;  // 0x2c8
    void* _2e0 = nullptr;                                   // 0x2e0
};

}  // namespace ksys::evt
