#include "aal/SoundSourceUnifierSource.h"

#include "aal/Handle.h"
#include "aal/Shape.h"
#include "aal/SoundSource.h"
#include "aal/SoundSourceUnifierTarget.h"
#include "aal/SpatialCalculator.h"

namespace aal {

// NON_MATCHING: the compiler also zero-initialises the source list node because sead::ListNode has
// default member initializers, which the original constructor leaves untouched; the independent
// member stores are also scheduled in a different order.
SoundSourceUnifierSource::SoundSourceUnifierSource()
    : mSoundSource(nullptr), mUnifiable(nullptr), mTarget(nullptr) {}

SoundSourceUnifierSource::~SoundSourceUnifierSource() {
    finalize();
}

void SoundSourceUnifierSource::finalize() {
    mTarget = nullptr;
    mSoundSource = nullptr;
    mUnifiable = nullptr;
}

void SoundSourceUnifierSource::initialize(SoundSource* soundSource) {
    mTarget = nullptr;
    mSoundSource = soundSource;
    mUnifiable = &mUnifiablePosition;

    SpatialCalculator* const spatialCalculator = soundSource->getSpatialCalculator();
    if (spatialCalculator == nullptr)
        return;

    Shape* const shape = spatialCalculator->mSetting.mShape;
    if (shape != nullptr) {
        mUnifiable = shape;
        return;
    }

    spatialCalculator->mCriticalSection.lock();
    const sead::Matrix34f* const matrix = spatialCalculator->mSetting.mMatrix;
    if (matrix != nullptr) {
        mUnifiablePosition.mPosition = matrix->getTranslation();
        mUnifiable = &mUnifiablePosition;
    }
    spatialCalculator->mCriticalSection.unlock();
}

void SoundSourceUnifierSource::updatePosition_() {
    SpatialCalculator* const spatialCalculator = mSoundSource->getSpatialCalculator();
    if (spatialCalculator == nullptr)
        return;

    Shape* const shape = spatialCalculator->mSetting.mShape;
    if (shape != nullptr) {
        mUnifiable = shape;
        return;
    }

    spatialCalculator->mCriticalSection.lock();
    const sead::Matrix34f* const matrix = spatialCalculator->mSetting.mMatrix;
    if (matrix != nullptr) {
        mUnifiablePosition.mPosition = matrix->getTranslation();
        mUnifiable = &mUnifiablePosition;
    }
    spatialCalculator->mCriticalSection.unlock();
}

Handle SoundSourceUnifierSource::getTargetHandle() const {
    if (mTarget == nullptr)
        return Handle::cEmptyHandle;
    return mTarget->mHandle;
}

void SoundSourceUnifierSource::pause(bool pause, f32 fadeOut) {
    if (mTarget == nullptr)
        return;

    Handle handle = getTargetHandle();
    handle.pause(pause, fadeOut);
}

}  // namespace aal
