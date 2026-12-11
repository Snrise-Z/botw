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
    u32 _0c;                    // 0x0c
    f32 mPriority;              // 0x10
    s32 mReleaseCount;          // 0x14
    s32 mTimer;                 // 0x18
    u32 _1c;                    // 0x1c
};

static_assert(sizeof(Handle) == 0x20, "aal::Handle size mismatch");

}  // namespace aal
