#pragma once

#include "aal/ActiveSoundLimiter.h"

namespace aal {

/// Keeps the sources that were requested earliest, resolving ties in favour of the sources with
/// the highest request priority.
class ActiveSoundLimiterEarlier : public ActiveSoundLimiter {
public:
    ~ActiveSoundLimiterEarlier() override;

    u32 getDebuggerResultWhenLimit_() const override;
    void sortSoundSourceList_(sead::OffsetList<SoundSource>* list) const override;
    void sortSoundSourceArray_(sead::PtrArray<SoundSource>* array) const override;
};

}  // namespace aal
