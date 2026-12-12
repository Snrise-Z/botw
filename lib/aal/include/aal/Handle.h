#pragma once

#include <basis/seadTypes.h>

namespace aal {
class SoundSource;

class Handle {
public:
    Handle();

    bool isEnabled() const;
    bool isActive() const;
    void stop(f32 fade_out_time, f32 rate);
    SoundSource* getSoundSource();
    const SoundSource* getSoundSource() const;
    void attachSoundSource(SoundSource* source);

private:
    SoundSource* mSoundSource;  // 0x00
    u32 mSoundSourceId;         // 0x08
};

static_assert(sizeof(Handle) == 0x10, "aal::Handle size mismatch");

}  // namespace aal
