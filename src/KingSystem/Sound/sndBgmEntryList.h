#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// Holds the named BGM players that the sound system has loaded.
class BgmEntryList {
public:
    BgmEntryList();
    virtual ~BgmEntryList();

    /// Sets up the entry list.
    void init(sead::Heap* heap);

    /// Looks up the entry for `name`, creating and loading it if it is not loaded yet.
    /// @return whether the entry is available.
    bool acquire(const sead::SafeString& name);

    /// @return whether the entry for `name` is ready to be played.
    bool isReady(const sead::SafeString& name);

    /// Drops a reference to the entry for `name`.
    void release(const sead::SafeString& name);

private:
    void* mHead;                             // 0x08
    void* mTail;                             // 0x10
    u32 mCount;                              // 0x18
    u32 mCapacity;                           // 0x1c
    sead::CriticalSection mCriticalSection;  // 0x20
};
KSYS_CHECK_SIZE_NX150(BgmEntryList, 0x60);

}  // namespace ksys::snd
