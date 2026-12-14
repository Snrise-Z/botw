#include "aal/OutputDevice.h"

#include <new>

#include <math/seadMathCalcCommon.h>

#include "aal/FinalFxCtrl.h"
#include "aal/FinalOutputMeasure.h"
#include "aal/Interior.h"
#include "aal/InteriorSet.h"
#include "aal/OutputDeviceMultiSpeaker.h"

namespace aal {

OutputDevice::OutputDevice()
    : mInteriorSet(nullptr), mSurroundInteriorSet(nullptr), mStereoInteriorSet(nullptr),
      mVolumeScale(1.0f) {}

OutputDevice::~OutputDevice() {
    if (mSurroundInteriorSet != nullptr) {
        delete mSurroundInteriorSet;
        mSurroundInteriorSet = nullptr;
    }
    if (mStereoInteriorSet != nullptr) {
        delete mStereoInteriorSet;
        mStereoInteriorSet = nullptr;
    }
}

VirtualSurroundCtrl* OutputDevice::getVirtualSurroundCtrl() const {
    return nullptr;
}

FinalFxCtrl* OutputDevice::getFinalFxCtrl() const {
    return nullptr;
}

FinalOutputMeasure* OutputDevice::getFinalOutputMeasure() const {
    return nullptr;
}

void OutputDevice::calc() {}

void OutputDevice::drawInformation(sead::DrawContext*, sead::TextWriter*) const {}

void OutputDevice::initializeInterior(const sead::Buffer<InteriorType>& stereo_interiors,
                                      const sead::Buffer<InteriorType>& surround_interiors,
                                      sead::Heap* heap) {
    mStereoInteriorSet = new (heap, 8) InteriorSet();
    mStereoInteriorSet->initialize(stereo_interiors, heap);

    mSurroundInteriorSet = new (heap, 8) InteriorSet();
    mSurroundInteriorSet->initialize(surround_interiors, heap);
}

// NON_MATCHING: only the order of the interior-mode comparisons and the resulting block layout
// differ; the same member is assigned.
void OutputDevice::changeInterior(OutputMode mode) {
    switch (mode) {
    case OutputMode::Surround:
        mInteriorSet = mSurroundInteriorSet;
        break;
    case OutputMode::Stereo:
        mInteriorSet = mStereoInteriorSet;
        break;
    case OutputMode::Mono:
        mInteriorSet = nullptr;
        break;
    }
}

Interior* OutputDevice::getCurrentInterior(int index) const {
    if (mInteriorSet == nullptr)
        return nullptr;

    return mInteriorSet->getInterior(index);
}

void OutputDevice::setInteriorSize(f32 size) {
    if (size > 0.0f) {
        if (mSurroundInteriorSet != nullptr)
            mSurroundInteriorSet->setInteriorSize(size);
        if (mStereoInteriorSet != nullptr)
            mStereoInteriorSet->setInteriorSize(size);
    }
}

s32 OutputDevice::getSpeakerChannelAngleIdx(SpeakerChannel channel, int index) const {
    Interior* interior = getCurrentInterior(index);
    if (interior == nullptr)
        return 0;

    return interior->getSpeakerChannelAngleIdx(channel);
}

s32 OutputDevice::getNumOfInteriorMax() const {
    s32 num_max = 0;
    if (mSurroundInteriorSet != nullptr)
        num_max = sead::Mathi::max(mSurroundInteriorSet->getNumOfInterior(), 0);
    if (mStereoInteriorSet != nullptr)
        num_max = sead::Mathi::max(num_max, mStereoInteriorSet->getNumOfInterior());
    return num_max;
}

OutputDeviceMultiSpeaker::OutputDeviceMultiSpeaker()
    : mFinalFxCtrl(nullptr), mFinalOutputMeasure(nullptr) {}

OutputDeviceMultiSpeaker::~OutputDeviceMultiSpeaker() {
    if (mFinalFxCtrl != nullptr) {
        delete mFinalFxCtrl;
        mFinalFxCtrl = nullptr;
    }
    if (mFinalOutputMeasure != nullptr) {
        mFinalOutputMeasure->finalize();
        delete mFinalOutputMeasure;
        mFinalOutputMeasure = nullptr;
    }
}

void OutputDeviceMultiSpeaker::initializeFinalFxCtrl(DeviceType device, sead::Heap* heap) {
    mFinalFxCtrl = new (heap, 8) FinalFxCtrl(device);
}

void OutputDeviceMultiSpeaker::initializeFinalOutputMeasure(DeviceType device,
                                                            FinalOutputMeasure::InitializeArg arg,
                                                            sead::Heap* heap) {
    mFinalOutputMeasure = new (heap, 8) FinalOutputMeasure(device);
    mFinalOutputMeasure->initialize(arg, heap);
}

void OutputDeviceMultiSpeaker::calc() {
    if (mFinalOutputMeasure != nullptr)
        mFinalOutputMeasure->calc();
}

void OutputDeviceMultiSpeaker::drawInformation(sead::DrawContext* draw_context,
                                               sead::TextWriter* text_writer) const {
    if (mFinalOutputMeasure != nullptr)
        mFinalOutputMeasure->drawInformation(draw_context, text_writer);
}

FinalFxCtrl* OutputDeviceMultiSpeaker::getFinalFxCtrl() const {
    return mFinalFxCtrl;
}

FinalOutputMeasure* OutputDeviceMultiSpeaker::getFinalOutputMeasure() const {
    return mFinalOutputMeasure;
}

}  // namespace aal
