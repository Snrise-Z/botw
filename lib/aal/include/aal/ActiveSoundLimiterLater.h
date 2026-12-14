#pragma once

#include "aal/ActiveSoundLimiter.h"

namespace aal {

/// Keeps the sources that were requested latest, resolving ties in favour of the sources with the
/// highest request priority.
class ActiveSoundLimiterLater : public ActiveSoundLimiter {
public:
    ~ActiveSoundLimiterLater() override;

    u32 getDebuggerResultWhenLimit_() const override;
    void sortSoundSourceList_(sead::OffsetList<SoundSource>* list) const override;
    void sortSoundSourceArray_(sead::PtrArray<SoundSource>* array) const override;
};

}  // namespace aal
