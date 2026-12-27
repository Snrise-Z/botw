#include "KingSystem/Sound/sndRainEnvSound.h"

#include <container/seadPtrArray.h>
#include "KingSystem/Graphics/gfxSkyOcclusion.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Sound/sndEnvSoundChannel.h"
#include "aal/Handle.h"

namespace ksys::snd {

RainEnvSound::DefaultParam RainEnvSound::sDefaultParam = {
    0.5f,
    40.0f,
    15,
    0.08f,
    0.4f,
    5.0f,
    0.5f,
    1.0f,
    1.0f,
    0.8f,
    3.0f,
    2.0f,
    {
        {"RainBlueSky", 0.0f, 1.0f},
        {"RainLight", 0.5f, 1.9f},
        {"RainHeavy", 1.1f, 3.0f},
    },
};

void RainEnvSound::reset() {
    mShelter = 0.0f;
    mSmoothedHeight = 0.0f;
    mHeightDelayFrames = -1;
    mHasShelterSample = false;
    mRainIntensity = 0.0f;
    mBlueSkyRain = false;
    mBelowFreezing = false;
    mPlayerHeightAboveGround = 0.0f;
    mBlueSkyRainFade.setValueImmediate(0.0f);
    mFreezingFade.setValueImmediate(0.0f);
}

void RainEnvSound::stop() {
    fade(-1);
}

void RainEnvSound::fade(s32 fade_time) {
    for (auto& handle : mChannelHandles)
        env::fadeChannel(handle, fade_time);
}

f32 RainEnvSound::calcShelter(const sead::Vector3f& position) const {
    auto* system = gfx::System::instance();
    if (!system)
        return 0.0f;
    auto* sky = system->getSkyOcclusion();
    if (!sky || !(sky->mFlags & 2))
        return 0.0f;

    // Nearby cover only counts if the player is under cover at the center of the grid.
    f32 height = 0.0f;
    sky->getHeight(&height, {position.x, position.z});
    if (height <= position.y + 0.2f)
        return 0.0f;

    f32 covered = 1.0f;
    for (s32 x = -2; x <= 2; ++x) {
        for (s32 z = -2; z <= 2; ++z) {
            if (x == 0 && z == 0)
                continue;
            f32 sample = 0.0f;
            const sead::Vector2f point{position.x + x, position.z + z};
            gfx::System::instance()->getSkyOcclusion()->getHeight(&sample, point);
            if (sample > position.y + 0.2f)
                covered += 1.0f;
        }
    }
    return covered / 25.0f;
}

// NON_MATCHING: the address of sDefaultParam is loaded through the global offset table
// rather than computed directly. The channel loop matches.
void RainEnvSound::updateChannels(xlink2::UserInstanceSLink* user, f32 pitch, f32 filter) {
    if (!user)
        return;

    const f32 biquad_value = sDefaultParam.mBiquadScale * filter;
    for (s32 i = 0; i < NumChannels; ++i) {
        const auto& channel = sDefaultParam.mChannels[i];
        if (channel.mMinIntensity < mRainIntensity && mRainIntensity < channel.mMaxIntensity) {
            auto& handle = mChannelHandles[i];
            if (!env::getChannelEvent(handle))
                handle = user->searchAndEmit(channel.mAssetKey);
            if (!env::getChannelEvent(handle))
                continue;

            sead::FixedPtrArray<aal::Handle, 8> sounds;
            if (auto* event = env::getChannelEvent(handle)) {
                const u32 count = event->getSoundHandle(&sounds);
                for (u32 j = 0; j < count; ++j) {
                    sounds[j]->setPitch(pitch);
                    sounds[j]->setBiquadType(5);
                    sounds[j]->setBiquadValue(biquad_value);
                }
            }
        } else {
            env::fadeChannel(mChannelHandles[i], 0);
        }
    }
}

}  // namespace ksys::snd
