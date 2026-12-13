#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class SoundXLinkUserEntry;

/// A pool of XLink user instances used for sound, allocated for a fixed number of users.
class SoundXLinkUserPool {
public:
    SoundXLinkUserPool();
    virtual ~SoundXLinkUserPool();

    /// Destroys every entry in the pool and releases the entry buffer.
    void finalize();

private:
    s32 mNumEntries = 0;                      // 0x08
    SoundXLinkUserEntry* mEntries = nullptr;  // 0x10
};
KSYS_CHECK_SIZE_NX150(SoundXLinkUserPool, 0x18);

}  // namespace ksys::snd
