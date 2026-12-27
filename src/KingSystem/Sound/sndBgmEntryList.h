#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class BgmEntry;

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

    /// Starts or stops an existing entry without acquiring a reference.
    void start(const sead::SafeString& name);
    void stop(const sead::SafeString& name, f32 fade_sec);

    void stopAll(f32 fade_sec);
    void startObserved(f32 fade_sec);
    void stopObserved(f32 fade_sec);
    void clear();

    /// The returned entry is not retained. Only the lookup is protected by the lock.
    BgmEntry* find(const sead::SafeString& name);

private:
    sead::OffsetList<BgmEntry> mEntries;
    sead::CriticalSection mCriticalSection;
};
KSYS_CHECK_SIZE_NX150(BgmEntryList, 0x60);

BgmEntryList* getBgmEntryList();

}  // namespace ksys::snd
