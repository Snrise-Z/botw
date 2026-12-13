#pragma once

#include <prim/seadSafeString.h>

namespace ksys::res {
class Handle;
}

namespace ksys::snd {

/// Manages the BGM that is used by the current scene or event.
class SceneBgmEmitter {
public:
    /// Registers `name` with the emitter and loads its resources.
    void load(const sead::SafeString& name, res::Handle* handle, u64 mode);

    /// @return whether all resources for `name` are ready.
    bool isReady(const sead::SafeString& name);
};

}  // namespace ksys::snd
