#include "KingSystem/Sound/sndWindEnvSound.h"

namespace ksys::snd {

namespace {
// 2^32 / 360: converts an angle in degrees to 32-bit fixed point.
constexpr f32 cDegreeToFixedPoint = 11930465.0f;
}  // namespace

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

// NON_MATCHING: the compiler schedules the member stores in a different order and converts the
// angle values with a 32-bit integer conversion instead of a 64-bit one.
WindEnvSound::WindEnvSound()
    : mRotSpeedX(sDefaultParam.mRotSpeedX), mRotSpeedY(sDefaultParam.mRotSpeedY),
      mRotSpeedZ(sDefaultParam.mRotSpeedZ), mValue(0.0f), mFlags(0) {
    mRotation.x = 0.0f;
    mRotation.y = 0.0f;
    mRotation.z = 0.0f;

    for (s32 i = 0; i < 3; ++i) {
        mChannelOffset[i] = sead::Vector3f::zero;
        mChannelRotation[i] = 0;
        mChannelPitch[i] = 0.0f;
        mChannelVolume[i] = 1.0f;
        mChannelAngle[i] = static_cast<s32>(sDefaultParam.mAngle[i] * cDegreeToFixedPoint);
        mChannelDistMin[i] = sDefaultParam.mDistMin[i];
        mChannelDistMax[i] = sDefaultParam.mDistMax[i];
        mChannelRotOffset[i] = static_cast<u32>(i) * 0x55555580;
    }
}

WindEnvSound::~WindEnvSound() {}

}  // namespace ksys::snd
