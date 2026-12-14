#include "aal/Settings.h"

#include <basis/seadNew.h>

#include "aal/FinalOutputMeasure.h"
#include "aal/OutputDevice.h"
#include "aal/OutputDeviceMultiSpeaker.h"
#include "aal/SDKFoundation.h"
#include "aal/SpeakerBalanceUnifierMgr.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"

namespace aal {

namespace {

// Fallback interiors used when the caller does not provide its own tables.
InteriorType cDefaultStereoInteriors[] = {InteriorType::Stereo};
InteriorType cDefaultSurroundInteriors[] = {InteriorType::Surround4point1ch,
                                            InteriorType::Surround5point1ch};

}  // namespace

Settings::~Settings() {
    if (mOutputDevice != nullptr) {
        delete mOutputDevice;
        mOutputDevice = nullptr;
    }
}

void Settings::initialize(VirtualSpeakerPlacement placement,
                          const sead::Buffer<InteriorType>* stereo_interiors,
                          const sead::Buffer<InteriorType>* surround_interiors, f32 scale,
                          sead::Heap* heap) {
    OutputDeviceMultiSpeaker* device = new (heap, 8) OutputDeviceMultiSpeaker();
    device->initializeFinalFxCtrl(DeviceType::TV, heap);
    mOutputDevice = device;

    const sead::Buffer<InteriorType> default_stereo(cDefaultStereoInteriors);
    const sead::Buffer<InteriorType> default_surround(cDefaultSurroundInteriors);
    device->initializeInterior(stereo_interiors ? *stereo_interiors : default_stereo,
                               surround_interiors ? *surround_interiors : default_surround, heap);
    mOutputDevice->changeInterior(mOutputMode);

    if (scale > 0.0f) {
        static_cast<OutputDeviceMultiSpeaker*>(mOutputDevice)
            ->initializeFinalOutputMeasure(DeviceType::TV, FinalOutputMeasure::InitializeArg{scale},
                                           System::instance()->getHeap());
    }

    // The output volumes are cached locally before the SDK foundation is updated.
    const f32 tv_volume = mTVOutputVolume;
    System::instance()->getSDKFoundation()->setTVOutputVolume(tv_volume);
    mTVOutputVolume = tv_volume;

    const f32 built_in_volume = mBuiltInSpeakerOutputVolume;
    System::instance()->getSDKFoundation()->setBuildInSpeakerOutputVolume(built_in_volume);
    mBuiltInSpeakerOutputVolume = built_in_volume;

    const f32 stereo_jack_volume = mStereoJackOutputVolume;
    System::instance()->getSDKFoundation()->setStereoJackOutputVolume(stereo_jack_volume);
    mStereoJackOutputVolume = stereo_jack_volume;
}

void Settings::calc() {
    mOutputDevice->calc();
}

void Settings::setBaseFPS(f32 fps) {
    if (fps > 0.0f) {
        mSoundSpeedPerFrame = mSoundSpeed * mLengthPerMeter / fps;
        mBaseFPS = fps;
        mFrameWaitIntervalStepRate = mFrameWaitIntervalStep / fps;
    }
}

void Settings::setFrameWaitIntervalStepRate(f32 rate) {
    if (rate > 0.0f) {
        mFrameWaitIntervalStep = rate;
        mFrameWaitIntervalStepRate = rate / mBaseFPS;
    }
}

void Settings::setLengthPerMeter(f32 length) {
    if (length > 0.0f) {
        mLengthPerMeter = length;
        mLengthPerMeterSquared = length * length;
        mSoundSpeedPerFrame = mSoundSpeed * length / mBaseFPS;
    }
}

f32 Settings::getDopplerPitchMin() const {
    if (mDopplerMode == 1)
        return 1.0f;
    return mDopplerPitchMin;
}

f32 Settings::getDopplerPitchMax() const {
    if (mDopplerMode == 1)
        return 1.0f;
    return mDopplerPitchMax;
}

void Settings::setSpeakerBalanceMode(OutputMode mode, SpeakerBalanceMode balance_mode) {
    const s32 index = getSpeakerBalanceModeIndex(mode);
    mSpeakerBalanceMode[index] = balance_mode;

    SpeakerBalanceUnifierMgr* mgr = SystemAccessor::getSpeakerBalanceUnifierMgr();
    if (mgr != nullptr) {
        mgr->setupUnifierSpeakerBalanceTable();
        mgr->setupInteriorSize();
    }
}

SpeakerBalanceMode Settings::getCurrentSpeakerBalanceMode(DeviceType device) const {
    // Only the TV device exists, so the device does not affect the selected balance mode.
    const s32 device_index = static_cast<s32>(device);
    (void)device_index;
    return mSpeakerBalanceMode[getSpeakerBalanceModeIndex(mOutputMode)];
}

}  // namespace aal
