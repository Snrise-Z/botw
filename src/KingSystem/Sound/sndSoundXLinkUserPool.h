#pragma once

#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::xlink {
class PropertyTable;
}

namespace ksys::snd {

class SoundXLinkUserEntry;

/// A pool of XLink user instances used for sound, allocated for a fixed number of users.
class SoundXLinkUserPool {
public:
    SoundXLinkUserPool();
    virtual ~SoundXLinkUserPool();

    void init(const sead::Buffer<const char*>& names, const xlink::PropertyTable* properties,
              sead::Heap* heap);
    void finalize();
    void calc();

    /// The first reference wakes the user and requests its resources.
    SoundXLinkUserEntry* acquireUser(const sead::SafeString& name);

private:
    sead::Buffer<SoundXLinkUserEntry> mEntries;
};
KSYS_CHECK_SIZE_NX150(SoundXLinkUserPool, 0x18);

}  // namespace ksys::snd
