#include "aal/SpatialSetting.h"

#include <cfloat>

#include "aal/AttenuationMgr.h"
#include "aal/Meter.h"
#include "aal/Shape.h"
#include "aal/SystemAccessor.h"

namespace aal {

SpatialSetting::SpatialSetting() {
    mSpatialCalculatorSetting.mFlags = 0;
    mSpatialCalculatorSetting.mAreaActiveFlags = 0;
    mSpatialCalculatorSetting.initialize();
    reset();
}

SpatialSetting::~SpatialSetting() = default;

void SpatialSetting::reset() {
    mActorMatrix = sead::Matrix34f::ident;
    mVelocity = sead::Vector3f::zero;
    mPositioned = true;
    mPositionFollow = true;
    mForceNew = false;
    mSpatialCalculatorSetting.initialize();
    mSpatialCalculatorSetting.mMatrix = &mActorMatrix;
    mSpatialCalculatorSetting.mVelocity = &mVelocity;
}

void SpatialSetting::setPositioned(bool enabled) {
    mPositioned = enabled;
}

void SpatialSetting::setPositionFollow(bool enabled) {
    mPositionFollow = enabled;
}

void SpatialSetting::setActorMatrix(const sead::Matrix34f& matrix) {
    mActorMatrix = matrix;
    mSpatialCalculatorSetting.mMatrix = &mActorMatrix;
}

void SpatialSetting::setVelocity(const sead::Vector3f& velocity) {
    mVelocity = velocity;
    mSpatialCalculatorSetting.mVelocity = &mVelocity;
}

void SpatialSetting::setActorPositioning(const sead::Vector3f& position,
                                         const sead::Vector3f& rotation) {
    mActorMatrix.makeRT(rotation, position);
    mSpatialCalculatorSetting.mMatrix = &mActorMatrix;
}

void SpatialSetting::getPosition(sead::Vector3f* position) const {
    if (position != nullptr)
        mActorMatrix.getTranslation(*position);
}

void SpatialSetting::setAttenuator(const sead::SafeStringBase<char>& name) {
    AttenuationMgr* const mgr = SystemAccessor::getAttenuationMgr();
    if (mgr == nullptr)
        return;

    Attenuator* const attenuator = mgr->findAttenuatorOrDefault(name);
    if (attenuator != nullptr)
        mSpatialCalculatorSetting.mAttenuator = attenuator;
}

void SpatialSetting::setDopplerFactor(f32 factor) {
    mSpatialCalculatorSetting.mDopplerFactor = factor;
}

void SpatialSetting::setSoundSourceSize(f32 size) {
    if (size >= 0.0f)
        mSpatialCalculatorSetting.mSoundSourceSize = Meter::toLength(size);
}

void SpatialSetting::setUseSoundSourceSizeForAttenuation(bool enabled) {
    mSpatialCalculatorSetting.mFlags = enabled ? (mSpatialCalculatorSetting.mFlags | 0x4) :
                                                 (mSpatialCalculatorSetting.mFlags & ~0x4);
}

void SpatialSetting::setRotatingStereoEnabled(bool enabled) {
    mSpatialCalculatorSetting.mFlags = enabled ? (mSpatialCalculatorSetting.mFlags | 0x10) :
                                                 (mSpatialCalculatorSetting.mFlags & ~0x10);
}

void SpatialSetting::setListenerDirectivityEnabled(bool enabled) {
    mSpatialCalculatorSetting.mFlags = enabled ? (mSpatialCalculatorSetting.mFlags | 0x20) :
                                                 (mSpatialCalculatorSetting.mFlags & ~0x20);
}

void SpatialSetting::setUnified(bool enabled) {
    mSpatialCalculatorSetting.mFlags = enabled ? (mSpatialCalculatorSetting.mFlags | 0x2) :
                                                 (mSpatialCalculatorSetting.mFlags & ~0x2);
}

void SpatialSetting::setSpatialCalculatorSetting(const SpatialCalculator::Setting& setting) {
    mSpatialCalculatorSetting = setting;
}

void SpatialSetting::setShape(Shape* shape) {
    mSpatialCalculatorSetting.mShape = shape;
}

void SpatialSetting::setUserParam(u64 param) {
    mSpatialCalculatorSetting.mUserParam = param;
}

}  // namespace aal
