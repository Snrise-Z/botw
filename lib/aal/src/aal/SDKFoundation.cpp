#include "aal/SDKFoundation.h"

#include <cstring>

#include <basis/seadNew.h>
#include <filedevice/seadFileDevice.h>
#include <filedevice/seadFileDeviceMgr.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include <nn/audio.h>

#include "nn/atk/SoundSystem.h"
#include "nn/atk/detail/HardwareManager.h"
#include "nn/atk/detail/StreamSoundRuntime.h"
#include "nn/atk/detail/Util.h"

#include "aal/MemoryPoolManager.h"
#include "aal/OutputMode.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"

namespace aal {

namespace {

/// Names of the output devices the OS reports, looked up once during initialisation so that the
/// volume setters can target the right output.
nn::audio::AudioDeviceName sOutputDeviceNames[3];

/// Upper bound accepted by the OS volume setters.
constexpr f32 cMaxOutputVolume = 128.0f;

/// Alignment of the work buffers handed to the sound system.
constexpr s32 cBufferAlignment = 0x1000;

/// Size the sound heap gets when the caller does not ask for a specific one.
constexpr u64 cDefaultSoundHeapSize = 0x8000;

/// Id of the sound data that is loaded into the sound heap right after initialisation, and the
/// load flags that request every part of it.
constexpr u32 cSoundDataId = 0x6000000;
constexpr u32 cSoundDataLoadFlags = 0xffffffff;

/// Number of output device names requested from the OS.
constexpr s32 cNumAudioDevices = 3;

}  // namespace

SDKFoundation::InitializeArg::InitializeArg()
    : mNumChannels(4), mSoundHeapSize(0x4000), mStreamHeapSize(0x20000), mHeapMode(3),
      mConeHeapSize(0x4000), mMemorySizeRate(1.0f), mStreamCacheSize(0), mNumSoundSource(5),
      mHeapOverride(nullptr), mArchivePath(nullptr), mSoundHeapBufferSize(0), mSoundPlayerCount(1),
      mSampleRate(32000), mWorkerCount(0x60), mStreamReadCacheSize(0x20000) {}

// NON_MATCHING: the compiler emits the trailing FixedSafeString setup stores in a different order
// and merges the duplicated vtable and empty-string termination stores; the constructor call
// sequence and every initialised value are identical.
SDKFoundation::SDKFoundation()
    : mSoundDataManager(), mFsSoundArchive(), mSoundArchivePlayer(), mSoundHeap() {}

SDKFoundation::~SDKFoundation() {
    finalize();
}

void SDKFoundation::finalize() {
    if (!mInitialized)
        return;

    if (mSoundArchivePlayer.IsAvailable())
        mSoundArchivePlayer.Finalize();

    if (mStreamBuffer != nullptr) {
        delete[] mStreamBuffer;
        mStreamBuffer = nullptr;
    }
    if (mStreamCache != nullptr) {
        delete[] mStreamCache;
        mStreamCache = nullptr;
    }

    if (mSoundDataManager.getSoundArchiveLoader().IsAvailable())
        mSoundDataManager.Finalize();

    if (mSoundDataManagerMemory != nullptr) {
        delete[] mSoundDataManagerMemory;
        mSoundDataManagerMemory = nullptr;
    }

    if (mFsSoundArchive.IsAvailable())
        mFsSoundArchive.Close();

    if (mSoundArchiveFileBuffer != nullptr) {
        delete[] mSoundArchiveFileBuffer;
        mSoundArchiveFileBuffer = nullptr;
    }
    if (mSoundArchiveHeader != nullptr) {
        delete[] mSoundArchiveHeader;
        mSoundArchiveHeader = nullptr;
    }

    if (mSoundHeap.isCreated())
        mSoundHeap.Destroy();

    if (mSoundHeapMemory != nullptr) {
        delete[] mSoundHeapMemory;
        mSoundHeapMemory = nullptr;
    }

    nn::atk::SoundSystem::Finalize();

    if (mSoundSystemMemory != nullptr) {
        delete[] mSoundSystemMemory;
        mSoundSystemMemory = nullptr;
    }

    mInitialized = false;
}

void SDKFoundation::calc() {
    if (!mInitialized)
        return;
    if (!nn::atk::SoundSystem::IsInitialized())
        return;
    if (!mSoundArchivePlayer.IsAvailable())
        return;

    mSoundArchivePlayer.Update();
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

// NON_MATCHING: every call, condition and stored value is the same as in the original, only the
// code generation differs: the argument copy is emitted as a single bulk copy instead of a bulk
// copy plus the trailing fields, the two identical sound player count loads are merged into one,
// and a few unrelated stores are scheduled in a different order.
void SDKFoundation::initialize(const InitializeArg& arg, sead::Heap* heap) {
    if (mInitialized)
        return;

    mArg = arg;
    mHeap = heap;

    // The sound system allocates its work buffer from the current heap of the calling thread, so
    // the argument heap is temporarily made current.
    {
        sead::ScopedCurrentHeapSetter currentHeapSetter(heap);

        nn::atk::SoundSystem::SoundSystemParam param;
        param.mNumChannels = arg.mNumChannels;
        param.mSoundHeapSize = arg.mSoundHeapSize;
        param.mHeapMode = arg.mHeapMode;
        param.mConeHeapSize = arg.mConeHeapSize;
        param.mSoundPlayerCount = arg.mSoundPlayerCount;
        param.mSoundPlayerCountMax = arg.mSoundPlayerCount;
        param.mSampleRate = arg.mSampleRate;
        param.mWorkerCount = arg.mWorkerCount;
        param.mEnable = true;
        param.mStreamReadCacheSize = arg.mStreamReadCacheSize;

        const u64 soundSystemSize = nn::atk::SoundSystem::GetRequiredMemSize(param);
        mSoundSystemMemory = new (mHeap, cBufferAlignment) u8[soundSystemSize];
        nn::atk::SoundSystem::Initialize(param, reinterpret_cast<u64>(mSoundSystemMemory),
                                         soundSystemSize);
    }

    mFsSoundArchive.Open(arg.mArchivePath);

    {
        sead::FixedSafeString<512> path;
        path = arg.mArchivePath;
        path.replaceString("content://", "");

        // The archive is opened through the file device manager once; the size read here is not
        // used any further.
        sead::FileHandle handle;
        sead::FileDeviceMgr::instance()->tryOpen(&handle, path.cstr(),
                                                 sead::FileDevice::cFileOpenFlag_ReadOnly, 0);
        if (handle.getDevice() != nullptr) {
            handle.getFileSize();
            handle.close();
        }
    }

    {
        const u32 headerSize = mFsSoundArchive.getFileHeader().GetInfoBlockSize();
        mSoundArchiveHeader = new (mHeap, cBufferAlignment) u8[headerSize];
        mFsSoundArchive.LoadHeader(mSoundArchiveHeader, headerSize);
    }

    {
        const u64 size = mSoundDataManager.GetRequiredMemSize(&mFsSoundArchive);
        mSoundDataManagerMemory = new (mHeap, cBufferAlignment) u8[size];
        mSoundDataManager.Initialize(&mFsSoundArchive, mSoundDataManagerMemory, size);
    }

    const u64 playerMemorySize = nn::atk::SoundArchivePlayer::GetRequiredMemSize(&mFsSoundArchive);
    mSoundArchivePlayerMemory = new (mHeap, cBufferAlignment) u8[playerMemorySize];

    // The stream sound runtime accepts between two and five sound sources per stream sound.
    if (arg.mNumSoundSource >= 2 && arg.mNumSoundSource <= 5 &&
        !mSoundArchivePlayer.mIsInitialized) {
        mSoundArchivePlayer.mStreamSoundRuntime.mNumSoundSource = arg.mNumSoundSource;
    }

    const u64 requiredStreamBufferSize =
        mSoundArchivePlayer.GetRequiredStreamBufferSize(&mFsSoundArchive);
    const f32 streamBufferTimes = sead::Mathf::max(
        static_cast<f32>(mSoundArchivePlayer.GetRequiredStreamBufferTimes(&mFsSoundArchive)),
        arg.mMemorySizeRate);

    sead::Heap* streamBufferHeap = arg.mHeapOverride != nullptr ? arg.mHeapOverride : mHeap;
    const u64 streamBufferBytes =
        static_cast<u64>(static_cast<f32>(requiredStreamBufferSize) * streamBufferTimes);
    const u32 streamBufferSize =
        sead::Mathu::roundUp(static_cast<u32>(streamBufferBytes), cBufferAlignment);

    mStreamBuffer = new (streamBufferHeap, cBufferAlignment) u8[streamBufferSize];

    mMemoryPool.mName.format("StreamBuffer");
    mMemoryPool.mMemory = mStreamBuffer;
    mMemoryPool.mSize = streamBufferSize;
    SystemAccessor::getSystem()->getMemoryPoolManager()->requestAttachMemoryPool(
        &mMemoryPool, mStreamBuffer, streamBufferSize);

    u64 streamCacheSize = 0;
    if (arg.mStreamCacheSize != 0) {
        streamCacheSize = nn::atk::detail::StreamSoundRuntime::GetRequiredStreamCacheSize(
            &mFsSoundArchive, arg.mStreamCacheSize);
        mStreamCache = new (mHeap, cBufferAlignment) u8[streamCacheSize];
        mStreamCacheSize = streamCacheSize;
    }

    {
        nn::atk::SoundArchivePlayer::InitializeParam param;
        param.mSoundArchive = &mFsSoundArchive;
        param.mSoundDataManager = &mSoundDataManager;
        param.mMemory = mSoundArchivePlayerMemory;
        param.mMemorySize = playerMemorySize;
        param.mStreamBuffer = mStreamBuffer;
        param.mStreamBufferSize = streamBufferSize;
        param.mStreamCache = mStreamCache;
        param.mStreamCacheSize = streamCacheSize;
        param.mIsStreamInstanceMemoryAutoAllocated = true;
        param.mStreamInstanceMemory = nullptr;
        param.mStreamInstanceMemorySize = 0;
        param.mUserParamSize = 0;
        param.mAddonSoundArchiveCount = 0;

        mSoundArchivePlayer.Initialize(param);
    }

    const u64 soundHeapSize =
        arg.mSoundHeapBufferSize != 0 ? arg.mSoundHeapBufferSize : cDefaultSoundHeapSize;
    mSoundHeapMemory = new (mHeap, cBufferAlignment) u8[soundHeapSize];
    mSoundHeap.Create(mSoundHeapMemory, soundHeapSize);
    mSoundDataManager.getSoundArchiveLoader().LoadData(cSoundDataId, &mSoundHeap,
                                                       cSoundDataLoadFlags, 0);

    // Resolve the OS names of the outputs the game renders to, so that the volume setters can
    // address them.
    // The buffer has one slot more than the number of names requested from the OS.
    nn::audio::AudioDeviceName deviceNames[cNumAudioDevices + 1];
    const s32 numDevices = nn::audio::ListAudioDeviceName(deviceNames, cNumAudioDevices);
    for (s32 i = 0; i < numDevices; ++i) {
        if (std::strcmp(deviceNames[i].raw_name, "AudioTvOutput") == 0)
            std::memcpy(&sOutputDeviceNames[0], &deviceNames[i], sizeof(deviceNames[i]));
        else if (std::strcmp(deviceNames[i].raw_name, "AudioStereoJackOutput") == 0)
            std::memcpy(&sOutputDeviceNames[1], &deviceNames[i], sizeof(deviceNames[i]));
        else if (std::strcmp(deviceNames[i].raw_name, "AudioBuiltInSpeakerOutput") == 0)
            std::memcpy(&sOutputDeviceNames[2], &deviceNames[i], sizeof(deviceNames[i]));
    }

    mInitialized = true;
}

}  // namespace aal
