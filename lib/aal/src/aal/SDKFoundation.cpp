#include "aal/SDKFoundation.h"

#include <nn/audio.h>

#include "nn/atk/detail/HardwareManager.h"
#include "nn/atk/detail/Util.h"

#include "aal/OutputMode.h"

namespace aal {

namespace {

/// Device names reported to the OS. The sound archive reports the matching device entry so that
/// the volume setters can target the right output.
nn::audio::AudioDeviceName sOutputDeviceNames[3];

/// Upper bound accepted by the OS volume setters.
constexpr f32 cMaxOutputVolume = 128.0f;

}  // namespace

SDKFoundation::InitializeArg::InitializeArg()
    : mNumChannels(4), mSoundHeapSize(0x4000), mStreamHeapSize(0x20000), mHeapMode(3),
      mConeHeapSize(0x4000), mMemorySizeRate(1.0f), mStreamCacheSize(0), mNumSoundSource(5),
      mHeapOverride(nullptr), mArchivePath(nullptr), mSoundHeapBufferSize(0), mSoundPlayerCount(1),
      mSampleRate(32000), mWorkerCount(0x60), mStreamReadCacheSize(0x20000) {}

// NON_MATCHING: the library headers for the embedded nn::atk members are laid out differently from
// the game's, so the compiler emits different member offsets for the constructors and the
// zero-initialised pointer block; the call sequence and every store are otherwise identical.
SDKFoundation::SDKFoundation()
    : mSoundDataManager(), mFsSoundArchive(), mSoundArchivePlayer(), mSoundHeap() {}

// NON_MATCHING: see the constructor; the member destructors are called at different offsets for
// the same reason.
SDKFoundation::~SDKFoundation() {
    finalize();
}

void SDKFoundation::setOutputMode(OutputMode mode, DeviceType device) {
    u32 modeIndex = static_cast<s32>(mode);
    modeIndex = modeIndex < 3 ? modeIndex : 1;

    // The hardware manager currently only renders to the TV output, so the requested device is not
    // forwarded yet.
    nn::atk::OutputDevice outputDevice = nn::atk::OutputDevice_TV;
    if (static_cast<s32>(device) != 0)
        outputDevice = nn::atk::OutputDevice_TV;

    nn::atk::detail::Util::Singleton<nn::atk::detail::driver::HardwareManager>::GetInstance()
        ->SetOutputMode(static_cast<nn::atk::OutputMode>(modeIndex), outputDevice);
}

void SDKFoundation::setTVOutputVolume(f32 volume) {
    if (volume >= 0.0f && volume <= cMaxOutputVolume)
        nn::audio::SetAudioDeviceOutputVolume(&sOutputDeviceNames[0], volume);
}

void SDKFoundation::setBuildInSpeakerOutputVolume(f32 volume) {
    if (volume >= 0.0f && volume <= cMaxOutputVolume)
        nn::audio::SetAudioDeviceOutputVolume(&sOutputDeviceNames[2], volume);
}

void SDKFoundation::setStereoJackOutputVolume(f32 volume) {
    if (volume >= 0.0f && volume <= cMaxOutputVolume)
        nn::audio::SetAudioDeviceOutputVolume(&sOutputDeviceNames[1], volume);
}

}  // namespace aal
