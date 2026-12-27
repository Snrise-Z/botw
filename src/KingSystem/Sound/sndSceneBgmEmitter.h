#pragma once

#include <aal/Handle.h>
#include <aal/SimpleTimedFader.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace aal {
class Emitter;
}

namespace sead {
class Heap;
}

namespace ksys::res {
class Handle;
}

namespace ksys::snd {

/// Manages the BGM that is used by the current scene or event.
class SceneBgmEmitter {
public:
    explicit SceneBgmEmitter(sead::Heap* heap);
    virtual ~SceneBgmEmitter();

    /// Registers `name` with the emitter and loads its resources.
    void load(const sead::SafeString& name, res::Handle* handle, u64 mode);

    /// @return whether all resources for `name` are ready.
    bool isReady(const sead::SafeString& name);

private:
    aal::Emitter* mEmitter = nullptr;
    aal::Handle mHandle;
    aal::SimpleTimedFader mVolumeFader{1.0f};
    sead::BitFlag8 mPlaybackFlags;
    sead::BitFlag8 mLoadedTrackMask;
    f32 mNonSurroundVolumeScale = 0.891f;
};
KSYS_CHECK_SIZE_NX150(SceneBgmEmitter, 0x40);

}  // namespace ksys::snd
