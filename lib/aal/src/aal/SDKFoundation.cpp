#include "aal/SDKFoundation.h"

#include <cstring>

#include <basis/seadNew.h>
#include <filedevice/seadFileDevice.h>
#include <filedevice/seadFileDeviceMgr.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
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

// NON_MATCHING: the compiler schedules the initialisation of the embedded MemoryPool differently
// (the pool fields are zeroed in a different order and one redundant string-termination store is
// merged away); the emitted function is otherwise identical and two instructions shorter.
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

    if (_be8 != nullptr) {
        delete[] _be8;
        _be8 = nullptr;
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

// NON_MATCHING: register allocation, stack frame layout and store scheduling differ (the
// parameters end up in different registers, the local buffers reuse the frame differently and the
// compiler coalesces some adjacent stores); the inlined sead string/file handling and the
// argument copy are also split into a different sequence of equivalent instructions. Every call
// and every store is the same as the original, and the emitted function is close to its size.
void SDKFoundation::initialize(const InitializeArg& arg, sead::Heap* heap) {
    if (mInitialized)
        return;

    mArg = arg;
    mHeap = heap;

    {
        sead::ScopedCurrentHeapSetter setter(heap);

        nn::atk::SoundSystem::SoundSystemParam param;
        param.mNumChannels = arg.mNumChannels;
        param.mSoundHeapSize = arg.mSoundHeapSize;
        param.mHeapMode = arg.mHeapMode;
        param.mConeHeapSize = arg.mConeHeapSize;
        param.mSoundPlayerCount = arg.mSoundPlayerCount;
        param.mSoundPlayerCountMax = arg.mSoundPlayerCount;
        param.mSampleRate = arg.mSampleRate;
        param.mWorkerCount = arg.mWorkerCount;
        param.mStreamReadCacheSize = arg.mStreamReadCacheSize;
        param.mEnable = true;

        u64 memSize = nn::atk::SoundSystem::GetRequiredMemSize(param);
        mSoundSystemMemory = new (heap, 0x1000) u8[memSize];
        nn::atk::SoundSystem::Initialize(param, reinterpret_cast<u64>(mSoundSystemMemory), memSize);
    }

    mFsSoundArchive.Open(arg.mArchivePath);

    {
        sead::FixedSafeString<512> path(arg.mArchivePath);
        path.replaceString("content://", "");

        sead::FileHandle handle;
        if (sead::FileDeviceMgr::instance()->tryOpen(
                &handle, path, sead::FileDevice::cFileOpenFlag_ReadOnly, 0) != nullptr) {
            handle.getFileSize();
            handle.close();
        }
    }

    {
        u32 size = mFsSoundArchive.getFileHeader().GetInfoBlockSize();
        mSoundArchiveHeader = new (heap, 0x1000) u8[size];
        mFsSoundArchive.LoadHeader(mSoundArchiveHeader, size);
    }

    {
        u64 size = mSoundDataManager.GetRequiredMemSize(&mFsSoundArchive);
        mSoundDataManagerMemory = new (heap, 0x1000) u8[size];
        mSoundDataManager.Initialize(&mFsSoundArchive, mSoundDataManagerMemory, size);
    }

    u64 playerMemSize = nn::atk::SoundArchivePlayer::GetRequiredMemSize(&mFsSoundArchive);
    mSoundArchivePlayerMemory = new (heap, 0x1000) u8[playerMemSize];

    if (arg.mNumSoundSource >= 2 && arg.mNumSoundSource <= 5) {
        if (!mSoundArchivePlayer.mNumSoundSourceSet)
            mSoundArchivePlayer.mNumSoundSource = arg.mNumSoundSource;
    }

    {
        f32 times =
            static_cast<f32>(mSoundArchivePlayer.GetRequiredStreamBufferTimes(&mFsSoundArchive));
        f32 rate = times > arg.mMemorySizeRate ? times : arg.mMemorySizeRate;
        sead::Heap* bufferHeap = arg.mHeapOverride != nullptr ? arg.mHeapOverride : mHeap;
        u64 size = static_cast<u64>(
            static_cast<f32>(mSoundArchivePlayer.GetRequiredStreamBufferSize(&mFsSoundArchive)) *
            rate);
        size = (size + 0xfff) & ~static_cast<u64>(0xfff);
        mStreamBuffer = new (bufferHeap, 0x1000) u8[size];

        mMemoryPool.mName.format("StreamBuffer");
        mMemoryPool.mMemory = mStreamBuffer;
        mMemoryPool.mSize = size;
        SystemAccessor::getSystem()->getMemoryPoolManager()->requestAttachMemoryPool(
            &mMemoryPool, mStreamBuffer, size);
    }

    if (arg.mStreamCacheSize != 0) {
        u64 size = nn::atk::detail::StreamSoundRuntime::GetRequiredStreamCacheSize(
            &mFsSoundArchive, arg.mStreamCacheSize);
        mStreamCache = new (heap, 0x1000) u8[size];
        mStreamCacheSize = size;
    } else {
        mStreamCache = nullptr;
    }

    {
        nn::atk::SoundArchivePlayer::InitializeParam param = {};
        param.mSoundArchive = &mFsSoundArchive;
        param.mSoundDataManager = &mSoundDataManager;
        param.mMemory = mSoundArchivePlayerMemory;
        param.mMemorySize = playerMemSize;
        param.mStreamBuffer = mStreamBuffer;
        param.mStreamBufferSize = mMemoryPool.mSize;
        param.mStreamCache = mStreamCache;
        param.mStreamCacheSize = mStreamCacheSize;
        param.mIsAdvancedWaveSoundEnabled = true;

        mSoundArchivePlayer.Initialize(param);
    }

    u64 heapSize = arg.mSoundHeapBufferSize != 0 ? arg.mSoundHeapBufferSize : 0x8000;
    mSoundHeapMemory = new (heap, 0x1000) u8[heapSize];
    mSoundHeap.Create(mSoundHeapMemory, heapSize);
    mSoundDataManager.getSoundArchiveLoader().LoadData(0x6000000, &mSoundHeap, 0xffffffff, 0);

    nn::audio::AudioDeviceName deviceNames[3];
    s32 numDevices = nn::audio::ListAudioDeviceName(deviceNames, 3);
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
