#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Sound/sndMusicMgr.h"

namespace aal {
class AudioResource;
}

namespace sead {
class Heap;
}

namespace ksys::res {
class Handle;
}

namespace ksys::snd {

class MusicMgr;
class ResourceList;

/// Manages the sound module's audio resources.
class ResourceManager {
public:
    /// Loads the resources listed in the "bars" file @p name into @p list.
    /// @param use_audio_arena Load into the audio overlay arena of the overlay arena system instead
    ///        of the arena the sound module owns.
    /// @param high_priority Request the loads on the higher-priority resource lane instead of the
    ///        default lane.
    void loadBars(const sead::SafeString& name, ResourceList* list, sead::Heap* heap,
                  bool use_audio_arena);

    /// Same as above, but the bars file is read from @p pack when it is not null.
    bool loadBars(const sead::SafeString& name, ResourceList* list, sead::Heap* heap,
                  bool use_audio_arena, bool high_priority, res::Handle* pack);

    /// Releases a resource list that was loaded with `loadBars`.
    void releaseResource(ResourceList* list);

    void onAudioResourceCreated(aal::AudioResource* resource);
    void onAudioResourceDestroyed(aal::AudioResource* resource);

private:
    u8 _00[0x828];

public:
    MusicMgr mMusicMgr;  // 0x828
};

}  // namespace ksys::snd
