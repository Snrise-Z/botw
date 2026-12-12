#include "KingSystem/Sound/sndSoundReverbArea.h"

namespace ksys::snd {

SoundReverbArea::SoundReverbArea()
    : mReverbSendAdd(0.0f), mReverbTimeAdd(0.0f), mEarlyReflectionFeedbackAdd(0.0f),
      mRoomHfAdd(0.0f), mReverbAdd(0.0f), mMerginDistance(0.0f), mFadeLevel(0.0f), mEnabled(0),
      _28{}, _30{} {}

void SoundReverbArea::setReverbSendAdd(f32 value) {
    mReverbSendAdd = value;
}

void SoundReverbArea::setReverbTimeAdd(f32 value) {
    mReverbTimeAdd = value;
}

void SoundReverbArea::setEarlyReflectionFeedbackAdd(f32 value) {
    mEarlyReflectionFeedbackAdd = value;
}

void SoundReverbArea::setRoomHfAdd(f32 value) {
    mRoomHfAdd = value;
}

void SoundReverbArea::setReverbAdd(f32 value) {
    mReverbAdd = value;
}

void SoundReverbArea::setMerginDistance(f32 value) {
    mMerginDistance = value;
}

void SoundReverbArea::setFadeLevel(f32 value) {
    mFadeLevel = value;
}

void SoundReverbArea::setEnabled(u32 value) {
    mEnabled = value;
}

}  // namespace ksys::snd
