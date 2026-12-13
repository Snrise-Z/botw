#pragma once

#include <prim/seadSafeString.h>

namespace ksys::snd {

/// Keeps track of the BGM definitions that have been registered for events.
class MusicMgr {
public:
    /// Unregisters the BGM definition with the given name.
    void remove(const sead::SafeString& name);
};

}  // namespace ksys::snd
