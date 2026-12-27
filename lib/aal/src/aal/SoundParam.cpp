#include "aal/SoundParam.h"

#include <math/seadMathCalcCommon.h>

namespace aal {

SoundParam::SoundParam() {
    reset();
}

void SoundParam::reset() {
    mVolume = 1.0f;
    mPitch = 1.0f;
    mLfe = 0.0f;
    mLpf = 0.0f;
    mBiquadType = -1;
    mBiquadValue = 0.0f;
    for (f32& volume : mDeviceVolume)
        volume = -1.0f;
    for (f32& volume : mBusVolume)
        volume = -1.0f;
    mAngleIdx = 0;
    mSpread = 0.0f;
}

void SoundParam::setVolume(f32 volume) {
    if (volume >= 0.0f)
        mVolume = volume;
}

void SoundParam::setDeviceVolume(DeviceType device, f32 volume) {
    mDeviceVolume[device] = volume;
}

void SoundParam::setBusVolume(BusType bus, f32 volume) {
    mBusVolume[bus] = volume;
}

void SoundParam::setPitch(f32 pitch) {
    if (pitch >= 0.0f)
        mPitch = pitch;
}

void SoundParam::setLfe(f32 lfe) {
    mLfe = lfe;
}

void SoundParam::setLpf(f32 lpf) {
    mLpf = lpf;
}

void SoundParam::setBiquadFilter(s32 type, f32 value) {
    mBiquadType = type;
    mBiquadValue = value;
}

void SoundParam::setBiquadType(s32 type) {
    mBiquadType = type;
}

void SoundParam::setBiquadValue(f32 value) {
    mBiquadValue = value;
}

void SoundParam::setAngle(f32 angle) {
    // Convert signed radians before wrapping the index to a single revolution.
    mAngleIdx = u32(s64(angle * (sead::Mathf::cHalfRoundIdx / sead::Mathf::pi())));
}

void SoundParam::setAngleIdx(u32 angle_idx) {
    mAngleIdx = angle_idx;
}

void SoundParam::setSpread(f32 spread) {
    mSpread = spread;
}

void SoundParam::clampExceptVolume() {
    mPitch = sead::Mathf::clampMin(mPitch, 0.0f);
    mLfe = sead::Mathf::clamp(mLfe, 0.0f, 2.0f);
    if (mBiquadType < 0)
        mBiquadType = 3;  // Band-pass in SoundController::setBiquadFilter.
    mLpf = sead::Mathf::clamp(mLpf, 0.0f, 1.0f);
    mBiquadValue = sead::Mathf::clamp(mBiquadValue, 0.0f, 1.0f);
    mSpread = sead::Mathf::clamp(mSpread, -1.0f, 1.0f);
}

void SoundParam::clampMinBusVolume() {
    for (f32& volume : mBusVolume)
        volume = sead::Mathf::clampMin(volume, 0.0f);
}

// A negative device or bus volume means that this source has no gain for that output.
static void aggregateVolume(f32& volume, f32 gain) {
    if (gain >= 0.0f) {
        if (volume < 0.0f)
            volume = gain;
        else
            volume *= gain;
    }
}

void SoundParam::aggregate(SoundParam* dst, const SoundParam& src) {
    dst->mVolume *= src.mVolume;
    for (s32 i = 0; i < DeviceType::size(); ++i)
        aggregateVolume(dst->mDeviceVolume[i], src.mDeviceVolume[i]);
    for (s32 i = 0; i < BusType::size(); ++i)
        aggregateVolume(dst->mBusVolume[i], src.mBusVolume[i]);
    dst->mPitch *= src.mPitch;
    dst->mLfe += src.mLfe;
    dst->mLpf += src.mLpf;
    if (dst->mBiquadType < 0)
        dst->mBiquadType = src.mBiquadType;
    dst->mBiquadValue += src.mBiquadValue;
    dst->mAngleIdx += src.mAngleIdx;
    dst->mSpread += src.mSpread;
}

static f32 combinedVolume(f32 gain, f32 volume) {
    if (gain >= 0.0f) {
        if (volume < 0.0f)
            return gain;
        return gain * volume;
    }
    return volume;
}

void SoundParam::aggregate(SoundParam* dst, const SoundParam& src1, const SoundParam& src2) {
    dst->mVolume = src1.mVolume * src2.mVolume;
    for (s32 i = 0; i < DeviceType::size(); ++i)
        dst->mDeviceVolume[i] = combinedVolume(src2.mDeviceVolume[i], src1.mDeviceVolume[i]);
    for (s32 i = 0; i < BusType::size(); ++i)
        dst->mBusVolume[i] = combinedVolume(src2.mBusVolume[i], src1.mBusVolume[i]);
    dst->mPitch = src1.mPitch * src2.mPitch;
    dst->mLfe = src1.mLfe + src2.mLfe;
    dst->mLpf = src1.mLpf + src2.mLpf;
    if (src2.mBiquadType < 0)
        dst->mBiquadType = src1.mBiquadType;
    else
        dst->mBiquadType = src2.mBiquadType;
    dst->mBiquadValue = src1.mBiquadValue + src2.mBiquadValue;
    dst->mAngleIdx = src1.mAngleIdx + src2.mAngleIdx;
    dst->mSpread = src1.mSpread + src2.mSpread;
}

}  // namespace aal
