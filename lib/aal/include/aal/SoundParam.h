#pragma once

#include <basis/seadTypes.h>

#include "aal/BusType.h"
#include "aal/DeviceType.h"

namespace aal {

/// Sound parameters (volume, pitch, filters, ...) applied to a sound source.
class SoundParam {
public:
    SoundParam();
    SoundParam(const SoundParam& other);
    virtual ~SoundParam() = default;

    void reset();
    void clampExceptVolume();
    void clampMinBusVolume();

    static void copy(SoundParam* dst, const SoundParam& src);
    static void aggregate(SoundParam* dst, const SoundParam& src);
    static void aggregate(SoundParam* dst, const SoundParam& src1, const SoundParam& src2);
    static bool isInitial(const SoundParam& param);

    void setVolume(f32 volume);
    f32 getVolume() const { return mVolume; }
    f32 getSpread() const { return mSpread; }
    void setDeviceVolume(DeviceType device, f32 volume);
    void setBusVolume(BusType bus, f32 volume);
    void setPitch(f32 pitch);
    void setLfe(f32 lfe);
    void setLpf(f32 lpf);
    void setBiquadFilter(s32 type, f32 value);
    void setBiquadType(s32 type);
    void setBiquadValue(f32 value);
    void setAngle(f32 angle);
    void setAngleIdx(u32 angle_idx);
    void setSpread(f32 spread);
    f32 getPitch() const { return mPitch; }
    f32 getLpf() const { return mLpf; }

private:
    friend class SoundSource;

    f32 mVolume;                            // 0x08
    f32 mDeviceVolume[DeviceType::size()];  // 0x0c
    f32 mBusVolume[BusType::size()];        // 0x10
    f32 mPitch;                             // 0x20
    f32 mLfe;                               // 0x24
    f32 mLpf;                               // 0x28
    s32 mBiquadType;                        // 0x2c
    f32 mBiquadValue;                       // 0x30
    u32 mAngleIdx;                          // 0x34
    f32 mSpread;                            // 0x38
};
static_assert(sizeof(SoundParam) == 0x40, "aal::SoundParam size mismatch");

}  // namespace aal
