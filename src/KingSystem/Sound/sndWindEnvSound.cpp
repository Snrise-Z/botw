#include "KingSystem/Sound/sndWindEnvSound.h"

#include "KingSystem/Sound/sndEnvSoundChannel.h"

namespace ksys::snd {

namespace {
// 2^32 / 360: converts an angle in degrees to 32-bit fixed point.
constexpr f32 cDegreeToFixedPoint = 11930465.0f;
constexpr const char* cChannelNames[] = {"high", "middle", "low"};
}  // namespace

f32 WindEnvSound::sMinWindSpeed = 0.1f;
WindEnvSound::DefaultParam WindEnvSound::sDefaultParam = {
    10.0f,
    10.0f,
    22.5f,
    30.0f,
    -0.3f,
    {45.0f, 45.0f, 45.0f},
    {0.5f, 0.4f, 0.3f},
    {0.4f, 0.3f, 0.15f},
};

inline void WindEnvSound::resetChannel(s32 index) {
    mChannelPositions[index] = sead::Vector3f::zero;
    mChannelRotation[index] = 0;
    mRadius[index] = 0.0f;
    mRelativeRadius[index] = 1.0f;
}

// NON_MATCHING: the compiler schedules the member stores in a different order.
WindEnvSound::WindEnvSound()
    : mOrbitSpeed(sDefaultParam.mOrbitSpeed), mAngleModSpeed(sDefaultParam.mAngleModSpeed),
      mRadiusModSpeed(sDefaultParam.mRadiusModSpeed), mWindSpeed(0.0f), mFlags(0) {
    mOrbitAngle = 0;
    mAnglePhase = 0;
    mRadiusPhase = 0;

    for (s32 i = 0; i < 3; ++i) {
        resetChannel(i);
        mAngleAmplitude[i] = u32(s64(sDefaultParam.mAngleAmplitude[i] * cDegreeToFixedPoint));
        mBaseRadius[i] = sDefaultParam.mBaseRadius[i];
        mRadiusAmplitude[i] = sDefaultParam.mRadiusAmplitude[i];
        mChannelRotOffset[i] = u32(i) * 0x55555580;
    }
}

WindEnvSound::~WindEnvSound() {}

void WindEnvSound::reset() {
    mOrbitAngle = 0;
    mAnglePhase = 0;
    mRadiusPhase = 0;
    for (s32 i = 0; i < 3; ++i)
        resetChannel(i);
    mWindSpeed = 0.0f;
}

void WindEnvSound::stop() {
    for (auto& handle : mChannelHandles)
        env::fadeChannel(handle);
}

// NON_MATCHING: accessing sMinWindSpeed through the global offset table adds one load and
// changes register allocation and the order of the threshold and handle reads in the loop.
void WindEnvSound::updateChannels(xlink2::UserInstanceSLink* user, bool resources_ready) {
    if (!user)
        return;
    if (!resources_ready) {
        for (auto& handle : mChannelHandles)
            env::fadeChannel(handle);
        return;
    }

    for (s32 i = 0; i < 3; ++i) {
        auto& handle = mChannelHandles[i];
        if (mWindSpeed >= sMinWindSpeed) {
            if (!env::getChannelEvent(handle))
                user->searchAndEmit(cChannelNames[i], &handle);
            if (auto* event = env::getChannelEvent(handle))
                event->setPos(mChannelPositions[i]);
        } else {
            env::fadeChannel(handle);
        }
    }
}

}  // namespace ksys::snd
