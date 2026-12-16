#include "aal/SoundController.h"

#include <new>

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>

#include "nn/atk/SoundHandle.h"
#include "nn/atk/StreamSoundHandle.h"
#include "nn/atk/WaveSoundHandle.h"
#include "nn/atk/detail/HardwareManager.h"
#include "nn/atk/detail/StreamSound.h"
#include "nn/atk/detail/WaveSound.h"

#include <nn/atk/atk_AuxBus.h>
#include <nn/atk/detail/atk_BasicSound.h>

#include "aal/ATKAccessor.h"
#include "aal/AssetInfo.h"
#include "aal/AssetType.h"
#include "aal/BiquadFilterPreset.h"
#include "aal/Settings.h"
#include "aal/SimpleTimedFader.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"

namespace aal {

bool SoundController::sChannelPriorityEnabled = true;
bool SoundController::sUseAmplitudePeak;
nn::atk::SoundArchivePlayer* SoundController::sSoundArchivePlayer = nullptr;

void SoundController::initPlayer() {
    sSoundArchivePlayer = ATKAccessor::getSoundArchivePlayer();
}

SoundController::SoundController()
    : mState(State::None), mFadeCurveType(FadeCurveType::Linear), mStartSampleOffset(0),
      mStreamRegionCallback(nullptr), mStreamRegionCallbackParam(nullptr), mVolume(1.0f),
      mChannelPriority(0x7f), mAssetInfo(nullptr), mFader(nullptr), mSoundHandle(nullptr) {}

SoundController::~SoundController() {
    if (mAssetInfo != nullptr) {
        delete mAssetInfo;
        mAssetInfo = nullptr;
    }
    if (mFader != nullptr) {
        delete mFader;
        mFader = nullptr;
    }
    nn::atk::SoundHandle* handle = mSoundHandle;
    if (handle != nullptr) {
        handle->DetachSound();
        delete handle;
        mSoundHandle = nullptr;
    }
}

void SoundController::initialize(sead::Heap* heap) {
    if (mAssetInfo == nullptr)
        mAssetInfo = new (heap, 8) AssetInfo();
    if (mFader == nullptr)
        mFader = new (heap, 8) SimpleTimedFader(1.0f);
    if (mSoundHandle == nullptr)
        mSoundHandle = new (heap, 8) nn::atk::SoundHandle();
}

void SoundController::finalize() {
    if (mAssetInfo != nullptr) {
        delete mAssetInfo;
        mAssetInfo = nullptr;
    }
    if (mFader != nullptr) {
        delete mFader;
        mFader = nullptr;
    }
    nn::atk::SoundHandle* handle = mSoundHandle;
    if (handle != nullptr) {
        handle->DetachSound();
        delete handle;
        mSoundHandle = nullptr;
    }
}

void SoundController::reset() {
    if (mSoundHandle != nullptr && mFader != nullptr && mSoundHandle->mSound != nullptr) {
        mFader->moveTo(0.0f, 0.0f);
        mState = State::Releasing;
    }

    if (mAssetInfo != nullptr)
        *mAssetInfo = AssetInfo();

    mFadeCurveType = FadeCurveType::Linear;
    mStartSampleOffset = 0;
    mChannelPriority = 0x7f;
    mStreamRegionCallback = nullptr;
    mStreamRegionCallbackParam = nullptr;
}

void SoundController::release(f32 fade_time) {
    if (mSoundHandle == nullptr || mFader == nullptr || mSoundHandle->mSound == nullptr)
        return;

    mFader->moveTo(0.0f, fade_time);
    mState = State::Releasing;
}

void SoundController::startPrepared() {
    if (mSoundHandle != nullptr && mSoundHandle->mSound != nullptr)
        mSoundHandle->mSound->StartPrepared();
}

// NON_MATCHING: the asset-info load is hoisted before the state store and the stream sound is kept
// in a register instead of being reloaded before the suspend query; only scheduling and register
// allocation differ.
void SoundController::calc() {
    if (mSoundHandle == nullptr || mFader == nullptr)
        return;

    if (mSoundHandle->mSound == nullptr) {
        mState = State::None;
        return;
    }

    mFader->calc();

    if (mSoundHandle != nullptr && mFader != nullptr) {
        const f32 volume =
            mVolume * SimpleTimedFader::toCurvedValue(mFadeCurveType, mFader->getValue());
        if (mSoundHandle->mSound != nullptr)
            mSoundHandle->mSound->SetVolume(volume, 0);
    }

    if (mState != State::Releasing)
        return;
    if (mFader->getValue() != mFader->getTargetValue())
        return;

    if (mSoundHandle->mSound != nullptr)
        mSoundHandle->mSound->Stop(0);
    mState = State::None;

    if (AssetType(mAssetInfo->mCategory) == AssetType::Stream) {
        nn::atk::StreamSoundHandle handle(mSoundHandle);
        if (handle.mSound != nullptr) {
            if (!handle.mSound->IsPause())
                handle.mSound->IsSuspendByLoadingDelay();
        }
        handle.DetachSound();
    }
}

void SoundController::pause(bool paused, f32 fade_time) {
    if (mSoundHandle == nullptr)
        return;

    Settings* settings = SystemAccessor::getSettings();
    if (settings == nullptr)
        return;

    const s32 fade_frames = static_cast<s32>(fade_time / settings->mFrameWaitIntervalStepRate);
    if (paused) {
        if (mState != State::Playing)
            return;
        if (mSoundHandle->mSound != nullptr)
            mSoundHandle->mSound->Pause(true, fade_frames);
        mState = State::Paused;
    } else {
        if (mState != State::Paused)
            return;
        if (mSoundHandle->mSound != nullptr)
            mSoundHandle->mSound->Pause(false, fade_frames);
        mState = State::Playing;
    }
}

// NON_MATCHING: the stream case is tested before the wave case, so the return-code branches are
// laid out differently; only block layout differs.
s32 SoundController::setAssetInfo(const AssetInfo& info) {
    if (mAssetInfo == nullptr)
        return 10;

    const s32 type = AssetType(info.mCategory).getArray_();
    if (type == AssetType::Wave) {
        *mAssetInfo = info;
        return 0;
    }
    if (type != AssetType::Stream)
        return 6;
    if ((SystemAccessor::getSettings()->mEnableFlags & 1) == 0)
        return 4;
    *mAssetInfo = info;
    return 0;
}

void SoundController::setFadeCurveType(FadeCurveType curve_type) {
    mFadeCurveType = curve_type;
}

void SoundController::setStartSampleOffset(u32 offset) {
    mStartSampleOffset = offset;
}

void SoundController::setStreamRegionCallback(StreamRegionCallback callback, void* param) {
    mStreamRegionCallback = callback;
    mStreamRegionCallbackParam = param;
}

void SoundController::setIgnorePrefetch(bool ignore) {
    if (mAssetInfo == nullptr)
        return;
    mAssetInfo->setIgnorePrefetch(ignore);
}

void SoundController::setPitch(f32 pitch) {
    if (mSoundHandle != nullptr && mSoundHandle->mSound != nullptr)
        mSoundHandle->mSound->SetPitch(pitch);
}

// NON_MATCHING: the preset index zero is materialised in a 64-bit register instead of a 32-bit
// one; only instruction selection differs.
void SoundController::setBiquadFilter(s32 type, f32 value) {
    BiquadFilterPreset* preset = System::instance()->getBiquadFilterPreset();
    if (preset != nullptr) {
        switch (type) {
        case 1:
            type = preset->getAtkRegisterNum(BiquadFilterPreset::PresetType::LowPass);
            break;
        case 2:
            type = preset->getAtkRegisterNum(BiquadFilterPreset::PresetType::HighPass);
            break;
        case 3:
            type = preset->getAtkRegisterNum(BiquadFilterPreset::PresetType::BandPass);
            break;
        case 4:
            type = preset->getAtkRegisterNum(BiquadFilterPreset::PresetType::BandPass2);
            break;
        case 5:
            type = preset->getAtkRegisterNum(BiquadFilterPreset::PresetType::BandPass3);
            break;
        }
    }

    if (mSoundHandle != nullptr && mSoundHandle->mSound != nullptr)
        mSoundHandle->mSound->SetBiquadFilter(type, value);
}

void SoundController::setLpf(f32 lpf) {
    if (mSoundHandle != nullptr && mSoundHandle->mSound != nullptr)
        mSoundHandle->mSound->SetLpfFreq(-lpf);
}

void SoundController::setBusVolume(BusType bus_type, f32 volume) {
    if (mSoundHandle == nullptr)
        return;

    switch (bus_type) {
    case BusType::Main:
        if (mSoundHandle->mSound != nullptr)
            mSoundHandle->mSound->SetMainSend(volume - 1.0f);
        break;
    case BusType::AuxA:
        if (mSoundHandle->mSound != nullptr)
            mSoundHandle->mSound->SetFxSend(nn::atk::AuxBus::AuxBus_A, volume);
        break;
    case BusType::AuxB:
        if (mSoundHandle->mSound != nullptr)
            mSoundHandle->mSound->SetFxSend(nn::atk::AuxBus::AuxBus_B, volume);
        break;
    case BusType::AuxC:
        if (mSoundHandle->mSound != nullptr)
            mSoundHandle->mSound->SetFxSend(nn::atk::AuxBus::AuxBus_C, volume);
        break;
    default:
        break;
    }
}

// NON_MATCHING: the all-zero test branches between the chunk loads instead of using a select;
// only instruction selection and scheduling differ.
u32 SoundController::setOutputLine(const sead::SafeArray<SpeakerChannelVolume, 1>* balance,
                                   s32 channel_num) {
    u32 output_line = 0;
    for (s32 i = 0; i < channel_num; ++i) {
        const SpeakerChannelVolume& volume = balance->mBuffer[i];
        const u64* bits = reinterpret_cast<const u64*>(volume.mVolume);
        output_line |= bits[0] != 0 || bits[1] != 0 || bits[2] != 0;
    }

    if (mSoundHandle != nullptr && mSoundHandle->mSound != nullptr)
        mSoundHandle->mSound->SetOutputLine(output_line);
    return output_line;
}

bool SoundController::checkDeviceEnabledOnOutputLine(DeviceType device, u32 output_line) {
    return (device.getRelativeIndex() & 1) != 0;
}

// NON_MATCHING: the scaled speaker mix and the wave/stream sound handles are placed in different
// slots of the same-sized stack frame; only the frame layout differs.
void SoundController::setSpeakerBalance(const SpeakerChannelVolume& balance, DeviceType device,
                                        s32 index, BusType, u32 flags, f32 volume) {
    switch (device) {
    case DeviceType::TV:
        break;
    default:
        return;
    }

    // The enumerators of nn::atk::MixMode are not modelled; the original enables mixing.
    const nn::atk::MixMode mix_mode = static_cast<nn::atk::MixMode>(1);

    nn::atk::MixParameter mix_parameter;
    for (s32 i = 0; i < 6; ++i)
        mix_parameter.mVolume[i] = balance.mVolume[i] * volume;

    if (sUseAmplitudePeak && mAssetInfo != nullptr)
        mAssetInfo->mReader.getAmplitudePeakValue();

    const s32 type = AssetType(mAssetInfo->mCategory).getArray_();
    if (type == AssetType::Wave) {
        nn::atk::WaveSoundHandle handle(mSoundHandle);
        if (handle.mSound != nullptr)
            handle.mSound->SetMixMode(mix_mode);
        if (handle.mSound != nullptr)
            handle.mSound->SetOutputChannelMixParameter(nn::atk::OutputDevice_TV, index,
                                                        mix_parameter);
        handle.DetachSound();
    } else if (type == AssetType::Stream) {
        nn::atk::StreamSoundHandle handle(mSoundHandle);
        if (handle.mSound != nullptr)
            handle.mSound->SetMixMode(mix_mode);
        if (handle.mSound != nullptr)
            handle.mSound->SetTrackChannelMixParameter(flags, index, mix_parameter);
        handle.DetachSound();
    }
}

// NON_MATCHING: the clamp is emitted with conditional selects instead of the branch/max/min
// sequence and the handle load is scheduled before the priority store; only instruction selection
// and scheduling differ.
void SoundController::setChannelPriority(f32 priority) {
    if (!sChannelPriorityEnabled)
        return;

    priority = sead::Mathf::clamp(priority, 0.0f, 1.0f);
    mChannelPriority = static_cast<s32>(priority * 127.0f);

    if (mSoundHandle == nullptr)
        return;

    nn::atk::WaveSoundHandle handle(mSoundHandle);
    if (handle.mSound != nullptr)
        handle.mSound->SetChannelPriority(mChannelPriority);
    handle.DetachSound();
}

// NON_MATCHING: the sample position is moved through a 32-bit register instead of a 64-bit one and
// the stack frame is laid out differently; only register selection and frame layout differ.
s32 SoundController::getPlayingSamplePos() const {
    if (mSoundHandle == nullptr || mAssetInfo == nullptr)
        return -1;

    s32 position = -1;
    const s32 type = AssetType(mAssetInfo->mCategory).getArray_();
    if (type == AssetType::Wave) {
        nn::atk::WaveSoundHandle handle(mSoundHandle);
        if (handle.mSound != nullptr)
            position = handle.mSound->GetPlaySamplePosition(true);
        handle.DetachSound();
    } else if (type == AssetType::Stream) {
        nn::atk::StreamSoundHandle handle(mSoundHandle);
        if (handle.mSound != nullptr)
            position = handle.mSound->GetPlaySamplePosition(true);
        handle.DetachSound();
    }
    return position;
}

// NON_MATCHING: the query result is normalised in place with a mask instead of the original
// test-and-branch; only instruction selection and block layout differ. The original keeps a fully
// framed call instead of returning through a tail call, which the declaration attribute reproduces.
bool SoundController::isInnerPaused() const {
    if (mSoundHandle == nullptr || mSoundHandle->mSound == nullptr)
        return false;
    return mSoundHandle->mSound->IsPause();
}

}  // namespace aal
