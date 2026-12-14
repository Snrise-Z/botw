#pragma once

#include "aal/ActiveSoundLimiter.h"

namespace aal {

/// Keeps the sources with the highest request priority, resolving ties in favour of the sources
/// that were requested earlier.
class ActiveSoundLimiterPriorityEarlier : public ActiveSoundLimiter {
public:
    ~ActiveSoundLimiterPriorityEarlier() override;

    u32 getDebuggerResultWhenLimit_() const override;
    void sortSoundSourceList_(sead::OffsetList<SoundSource>* list) const override;
    void sortSoundSourceArray_(sead::PtrArray<SoundSource>* array) const override;
};

}  // namespace aal
