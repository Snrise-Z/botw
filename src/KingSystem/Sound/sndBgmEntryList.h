#pragma once

#include <prim/seadSafeString.h>

namespace ksys::snd {

/// Holds the named BGM players that the sound system has loaded.
class BgmEntryList {
public:
    /// Looks up the entry for `name`, creating and loading it if it is not loaded yet.
    /// @return whether the entry is available.
    bool acquire(const sead::SafeString& name);

    /// @return whether the entry for `name` is ready to be played.
    bool isReady(const sead::SafeString& name);

    /// Drops a reference to the entry for `name`.
    void release(const sead::SafeString& name);
};

}  // namespace ksys::snd
