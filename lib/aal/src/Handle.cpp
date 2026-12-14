#include "aal/Handle.h"

#include "aal/SoundSource.h"

namespace aal {

Handle::Handle() : mSoundSource(nullptr), mSoundSourceId(0) {}

const Handle Handle::cEmptyHandle;

bool Handle::isEnabled() const {
    return getSoundSource() != nullptr;
}

bool Handle::isActive() const {
    const SoundSource* source = getSoundSource();
    return source && source->isActive();
}

void Handle::stop(f32 fade_out_time, f32 rate) {
    SoundSource* source = getSoundSource();
    if (source)
        source->stop(fade_out_time, rate);
}

void Handle::pause(bool paused, f32 fade_time) {
    SoundSource* source = getSoundSource();
    if (source)
        source->pause(paused, fade_time);
}

void Handle::pause(sead::BitFlag<u8> flags, bool paused, f32 fade_time) {
    SoundSource* source = getSoundSource();
    if (source)
        source->pause(flags, paused, fade_time);
}

void Handle::setVolume(f32 volume) {
    SoundSource* source = getSoundSource();
    if (source)
        source->mParam.setVolume(volume);
}

void Handle::setTrackVolume(sead::BitFlag<u32> flags, f32 volume) {
    SoundSource* source = getSoundSource();
    if (source)
        source->setTrackVolume(flags, volume);
}

void Handle::setPitch(f32 pitch) {
    SoundSource* source = getSoundSource();
    if (source)
        source->mParam.setPitch(pitch);
}

void Handle::setSpread(f32 spread) {
    SoundSource* source = getSoundSource();
    if (source)
        source->mParam.setSpread(spread);
}

void Handle::setLfe(f32 lfe) {
    SoundSource* source = getSoundSource();
    if (source)
        source->mParam.setLfe(lfe);
}

void Handle::setLpf(f32 lpf) {
    SoundSource* source = getSoundSource();
    if (source)
        source->mParam.setLpf(lpf);
}

void Handle::setBiquadFilter(s32 type, f32 value) {
    SoundSource* source = getSoundSource();
    if (source)
        source->mParam.setBiquadFilter(type, value);
}

void Handle::setBiquadType(s32 type) {
    SoundSource* source = getSoundSource();
    if (source)
        source->mParam.setBiquadType(type);
}

void Handle::setBiquadValue(f32 value) {
    SoundSource* source = getSoundSource();
    if (source)
        source->mParam.setBiquadValue(value);
}

void Handle::setFadeCurveType(FadeCurveType curve_type) {
    SoundSource* source = getSoundSource();
    if (source)
        source->mFadeCurveType = curve_type;
}

bool Handle::setStartDelayTime(f32 time) {
    SoundSource* source = getSoundSource();
    if (!source)
        return false;
    return source->setStartDelayTime(time);
}

bool Handle::setFadeInTime(f32 time) {
    SoundSource* source = getSoundSource();
    if (!source)
        return false;
    return source->setFadeInTime(time);
}

bool Handle::setReleaseCurveType(FadeCurveType curve_type) {
    SoundSource* source = getSoundSource();
    if (!source)
        return false;
    return source->setReleaseCurveType(curve_type);
}

bool Handle::setVirtualizeMode(VirtualizeMode mode) {
    SoundSource* source = getSoundSource();
    if (!source)
        return false;
    return source->setVirtualizeMode(mode);
}

bool Handle::isPaused() const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return false;
    return source->mPauseFlags != 0;
}

bool Handle::isPaused(sead::BitFlag<u8> flags) const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return false;
    return (source->mPauseFlags & flags) != 0;
}

bool Handle::isVirtualized() const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return false;
    return source->isVirtualized();
}

s32 Handle::getPlaySamplePosition() const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return 0;
    return source->getPlaySamplePosition();
}

f32 Handle::getPlayingTime() const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return 0.0f;
    return source->mPlayingTime;
}

const AssetInfo* Handle::getAssetInfo() const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return nullptr;
    return source->getAssetInfo();
}

const char* Handle::getAssetName() const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return nullptr;
    return source->getAssetName();
}

SoundGroup* Handle::getSoundGroup() const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return nullptr;
    return source->mSoundGroup;
}

const sead::SafeString& Handle::getSoundGroupName() const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return sead::SafeString::cEmptyString;
    return source->getSoundGroupName();
}

MarkerController* Handle::getMarkerController() const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return nullptr;
    return source->mMarkerController;
}

f32 Handle::getDelayTime() const {
    const SoundSource* source = getSoundSource();
    if (!source)
        return 0.0f;
    return source->mStartDelayTime;
}

SoundSource* Handle::getSoundSource() {
    if (!mSoundSource || mSoundSourceId != mSoundSource->mId)
        return nullptr;
    return mSoundSource;
}

const SoundSource* Handle::getSoundSource() const {
    if (!mSoundSource || mSoundSourceId != mSoundSource->mId)
        return nullptr;
    return mSoundSource;
}

SoundParam* Handle::getDefaultParamPtr() {
    SoundSource* source = mSoundSource;
    if (!source)
        return nullptr;
    SoundParam* param = &source->mDefaultParam;
    if (mSoundSourceId != source->mId)
        return nullptr;
    return param;
}

void Handle::attachSoundSource(SoundSource* source) {
    mSoundSource = source;
    if (source)
        mSoundSourceId = source->mId;
}

}  // namespace aal
