#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadThread.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::chm {

class World;

/// Global manager for the chemical simulation. Tracks the chemical worlds and owns the config.
class System : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(System)
public:
    System() = default;
    virtual ~System();

    void removeWorld(World* world);

    /// Records that an object is being destroyed while the chemical system is updating.
    /// Only active while the (debug) update flag is set.
    static void checkDebugDestroy(const void* object);

    sead::Heap* getHeap() const { return mHeap; }
    sead::CriticalSection& getCriticalSection() { return mCriticalSection; }
    u8 getUpdateFlags() const { return mUpdateFlags; }

private:
    sead::CriticalSection mCriticalSection;   // 0x28
    sead::PtrArray<World> mWorlds;            // 0x68
    sead::Heap* mHeap = nullptr;              // 0x78
    u32 _80 = 1;                              // 0x80
    u8 mUpdateFlags = 0;                      // 0x84
    u8 mUpdateDepth = 0;                      // 0x85
    sead::CriticalSection mCriticalSection2;  // 0x88
};
KSYS_CHECK_SIZE_NX150(System, 0xc8);

inline void System::checkDebugDestroy(const void* object) {
    if (sInstance->mUpdateFlags & 1) {
        sead::ThreadMgr::instance()->getCurrentThread();
        if (sInstance != object)
            sInstance->mUpdateDepth = 100;
    }
}

}  // namespace ksys::chm
