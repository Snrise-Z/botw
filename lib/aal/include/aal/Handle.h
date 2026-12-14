#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>

#include "aal/VirtualizeMode.h"
#include "xlink2/xlink2ResourceAccessorSLink.h"

namespace aal {

class AssetInfo;
class MarkerController;
class SoundGroup;
class SoundParam;
class SoundSource;

/// A handle to a playing sound source. The handle stays valid across virtualisation and
/// becomes inactive once the sound source it refers to has been replaced.
class Handle {
public:
    Handle();

    bool isEnabled() const;
    bool isActive() const;

    void stop(f32 fade_out_time, f32 rate);
    void pause(bool paused, f32 fade_time);
    void pause(sead::BitFlag<u8> flags, bool paused, f32 fade_time);

    void setVolume(f32 volume);
    void setTrackVolume(sead::BitFlag<u32> flags, f32 volume);
    void setPitch(f32 pitch);
    void setSpread(f32 spread);
    void setLfe(f32 lfe);
    void setLpf(f32 lpf);
    void setBiquadFilter(s32 type, f32 value);
    void setBiquadType(s32 type);
    void setBiquadValue(f32 value);
    void setFadeCurveType(FadeCurveType curve_type);

    bool setStartDelayTime(f32 time);
    bool setFadeInTime(f32 time);
    bool setReleaseCurveType(FadeCurveType curve_type);
    bool setVirtualizeMode(VirtualizeMode mode);

    bool isPaused() const;
    bool isPaused(sead::BitFlag<u8> flags) const;
    bool isVirtualized() const;
    s32 getPlaySamplePosition() const;
    f32 getPlayingTime() const;
    const AssetInfo* getAssetInfo() const;
    const char* getAssetName() const;
    SoundGroup* getSoundGroup() const;
    const sead::SafeString& getSoundGroupName() const;
    MarkerController* getMarkerController() const;
    f32 getDelayTime() const;

    SoundSource* getSoundSource();
    const SoundSource* getSoundSource() const;
    SoundParam* getDefaultParamPtr();
    void attachSoundSource(SoundSource* source);

    /// Handle that does not refer to any sound source.
    static const Handle cEmptyHandle;

private:
    SoundSource* mSoundSource;  // 0x00
    u32 mSoundSourceId;         // 0x08
};

static_assert(sizeof(Handle) == 0x10, "aal::Handle size mismatch");

}  // namespace aal
