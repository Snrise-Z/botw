#pragma once

#include <container/seadOffsetList.h>

namespace aal {

class SoundSource;

/// Limits the number of active sound sources of a group or emitter.
class ActiveSoundLimiter {
public:
    void calcLimit(sead::OffsetList<SoundSource>* list);
};

}  // namespace aal
