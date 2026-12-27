#include "aal/SpatialCalculator.h"

#include <cstring>
#include <math/seadMathCalcCommon.h>
#include <prim/seadScopedLock.h>

#include "aal/AttenuationCulling.h"
#include "aal/AttenuationDirectivity.h"
#include "aal/AttenuationMgr.h"
#include "aal/Attenuator.h"
#include "aal/Cone.h"
#include "aal/ConeFactory.h"
#include "aal/Curve.h"
#include "aal/Listener.h"
#include "aal/ListenerMgr.h"
#include "aal/Meter.h"
#include "aal/Settings.h"
#include "aal/Shape.h"
#include "aal/SystemAccessor.h"

namespace aal {

f32 SpatialCalculator::sMinVolume = 1.0f / 32768.0f;

// NON_MATCHING: the compiler emits the same member stores in a different order.
void SpatialCalculator::Setting::initialize() {
    mFlags = 0xd;
    mAreaActiveFlags = 0xffff;
    mMatrix = nullptr;
    mVelocity = nullptr;
    mAttenuator = nullptr;
    mUserParam = 0;
    mDopplerFactor = 0.0f;
    mSoundSourceSize = 0.0f;
    mShape = nullptr;
}

// NON_MATCHING: The compiler combines the two initial flag stores and uses the immediate value of
// DebuggerResult::None instead of loading it from constant data before reset.
SpatialCalculator::SpatialCalculator() {
    reset();
}

SpatialCalculator::~SpatialCalculator() {
    finalize();
}

void SpatialCalculator::finalize() {
    if (!mInitialized)
        return;

    if (mCone) {
        ConeFactory::instance()->destroy(mCone);
        mCone = nullptr;
    }
    mResults.freeBuffer();
    if (mSetting.mShape)
        mSetting.mShape->detachSpatialCalculator_(this);
    mInitialized = false;
}

void SpatialCalculator::initialize(s32 index, u32* dirtyCounter, sead::Heap* heap) {
    if (mInitialized)
        return;

    mResults.tryAllocBuffer(SystemAccessor::getListenerMgr()->getListenerNumMax(), heap, 8);
    mDirtyCounter = dirtyCounter;
    mReferenceCount = 0;
    mIndex = index;
    reset();
    mInitialized = true;
}

void SpatialCalculator::setup(const Setting& setting) {
    reset();
    mSetting = setting;
    if (mSetting.mSoundSourceSize > 0.0f && mSetting.isUnified())
        mSetting.mSoundSourceSize = 0.0f;

    if (!mSetting.mAttenuator) {
        if (auto* mgr = SystemAccessor::getAttenuationMgr())
            mSetting.mAttenuator = mgr->mDefaultAttenuator;
    }
    if (mSetting.mAttenuator) {
        if (auto* directivity = mSetting.mAttenuator->mAttenuationDirectivity) {
            mCone = ConeFactory::instance()->create();
            if (mCone) {
                const f32 inner = directivity->getInnerConeAngleRad();
                const f32 outer = directivity->getOuterConeAngleRad();
                mCone->setAngle(inner, outer);
            }
        }
    }
    if (mSetting.mShape)
        mSetting.mShape->attachSpatialCalculator_(this);
}

void SpatialCalculator::detachPositioningInfo() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCriticalSection);
    mSetting.mMatrix = nullptr;
    mSetting.mVelocity = nullptr;
}

bool SpatialCalculator::detachShape(bool detachPositioning) {
    if (!mSetting.mShape)
        return false;

    sead::ScopedLock<sead::CriticalSection> lock(&mCriticalSection);
    mSetting.mShape->detachSpatialCalculator_(this);
    mSetting.mShape = nullptr;
    if (detachPositioning)
        detachPositioningInfo();
    return true;
}

// NON_MATCHING: The setting stores are reordered and the default debugger result is folded to
// zero. The shape is still detached before clearing the setting and the result buffer is reset
// under the same lock.
void SpatialCalculator::reset() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCriticalSection);
    if (mSetting.mShape)
        mSetting.mShape->detachSpatialCalculator_(this);
    mSetting.initialize();
    if (mCone) {
        ConeFactory::instance()->destroy(mCone);
        mCone = nullptr;
    }

    // The pool skips this value when advancing its counter.
    mLastDirtyCounter = 0xffffffff;
    mVirtualized = false;
    if (mResults.isBufferReady()) {
        for (auto& result : mResults)
            result.reset();
    }
    mDebuggerResult = DebuggerResult::None;
}

// NON_MATCHING: The compiler reuses the buffer size and combines the signed range check with
// Buffer::get's unsigned check instead of reloading it. Negative indices and an unallocated buffer
// are rejected first.
SpatialCalcResult* SpatialCalculator::getResult(s32 index) const {
    if (index < 0 || !mResults.isBufferReady())
        return nullptr;
    if (index >= mResults.size())
        return nullptr;
    return mResults.get(index);
}

s32 SpatialCalculator::getResultNum() const {
    return mResults.isBufferReady() ? mResults.size() : 0;
}

// NON_MATCHING: The loop compares list nodes instead of their enclosing listeners and combines the
// audible flags with a boolean OR. All active listeners are still processed before updating the
// dirty counter.
bool SpatialCalculator::calc(bool stereo) {
    if (mLastDirtyCounter == *mDirtyCounter)
        return mVirtualized;

    sead::ScopedLock<sead::CriticalSection> lock(&mCriticalSection);
    if (!mSetting.mMatrix)
        return mVirtualized;
    if (mSetting.mShape)
        mSetting.mShape->setActorMatrixFromSpatialCalculator_(*mSetting.mMatrix);

    bool virtualized = true;
    if (!mSetting.isUnified()) {
        bool audible = false;
        const auto& listeners = SystemAccessor::getListenerMgr()->mListenerList;
        s32 index = 0;
        for (auto* node = listeners.firstNode(); node != listeners.endNode();
             node = node->next(), ++index) {
            auto* result = mResults.get(index);
            if (!result)
                continue;
            if (mSetting.mAreaActiveFlags & u16(1u << index)) {
                result->mIsValid = true;
                const auto* listener = listeners.getListenerFromNode(node);
                if (calcByListener_(result, *listener, index, stereo, &mDebuggerResult))
                    audible = true;
            } else {
                result->mIsValid = false;
            }
        }
        virtualized = !audible;
    }
    mLastDirtyCounter = *mDirtyCounter;
    mVirtualized = virtualized;
    return virtualized;
}

bool SpatialCalculator::calcByListener_(SpatialCalcResult* result, const Listener& listener,
                                        s32 listenerIndex, bool stereo,
                                        DebuggerResult* debuggerResult) {
    if (!result)
        return false;

    auto& worldMatrix = result->worldMatrix;
    if (mSetting.mMatrix)
        worldMatrix = *mSetting.mMatrix;
    if (mSetting.mShape) {
        sead::Vector3f position;
        mSetting.mShape->calcPositionByListener(listener, &position);
        worldMatrix.setTranslation(position);
    }
    if (mSetting.isUnified()) {
        if (debuggerResult)
            *debuggerResult = DebuggerResult::Unified;
        return true;
    }

    calcListenerDistanceAndDirectivity_(result, listener);
    if (!calcDistReduction_(result, listener, listenerIndex, debuggerResult))
        return false;

    if (mSetting.mShape && mSetting.mShape->usesSeparateAnglePosition()) {
        sead::Vector3f position;
        mSetting.mShape->calcPositionForAngle(listener, &position);
        sead::Matrix34f matrix;
        if (mSetting.mMatrix)
            matrix = *mSetting.mMatrix;
        matrix.setTranslation(position);
        listener.calcLocalMatrixForAngle(&result->localMatrix, matrix);
    } else {
        listener.calcLocalMatrixForAngle(&result->localMatrix, worldMatrix);
    }
    calcAngle_(result, listener, stereo);
    calcDoppler_(result, listener);
    return true;
}

void SpatialCalculator::beginReferred() {
    ++mReferenceCount;
}

void SpatialCalculator::endReferred() {
    if (mReferenceCount > 0)
        --mReferenceCount;
}

bool SpatialCalculator::isReferred() const {
    return mReferenceCount != 0;
}

bool SpatialCalculator::hasSetting(const Setting& setting) const {
    return std::memcmp(&mSetting, &setting, sizeof(Setting)) == 0;
}

void SpatialCalculator::calcListenerDistanceAndDirectivity_(SpatialCalcResult* result,
                                                            const Listener& listener) {
    sead::Vector3f position;
    result->worldMatrix.getTranslation(position);
    if (mSetting.mSoundSourceSize > 0.0f && mSetting.useSoundSourceSizeForAttenuation()) {
        sead::Vector3f listenerPos;
        listener.mMatrix.getTranslation(listenerPos);
        const sead::Vector3f delta = listenerPos - position;
        const f32 distance = delta.length();
        if (distance <= mSetting.mSoundSourceSize)
            position = listenerPos;
        else
            position = delta * (mSetting.mSoundSourceSize / distance) + position;
    }

    result->distance3D = listener.calcLocalDistance(position);
    if (mSetting.mAttenuator && (mSetting.isListenerDirectivityEnabled() ||
                                 mSetting.mAttenuator->mListenerDirectivityEnabled)) {
        result->listenerDirectivityRate = listener.mDirectivity.calcDistRate(position);
    } else {
        result->listenerDirectivityRate = 1.0f;
    }
}

// NON_MATCHING: Curve index temporaries use different stack addressing, the mute stores are
// reordered, and the cone filter test is shared between the two filter-curve paths. The three
// rejection thresholds and debugger codes are unchanged.
bool SpatialCalculator::calcDistReduction_(SpatialCalcResult* result, const Listener& listener,
                                           s32 /*listenerIndex*/, DebuggerResult* debuggerResult) {
    if (!result)
        return false;
    if (!mSetting.mAttenuator)
        return true;

    const f32 distance = Meter::toMeter(result->distance3D) * result->listenerDirectivityRate;
    Curve* distanceCurve = mSetting.mAttenuator->getCurve(DistanceParamTarget::Distance);
    f32 cullingGain = 1.0f;
    bool priorityDown = false;
    if (auto* culling = mSetting.mAttenuator->mAttenuationCulling) {
        cullingGain = culling->calcCullingGain(distance, distanceCurve);
        priorityDown = culling->isPriorityDownEnabled();
    } else if (distanceCurve) {
        cullingGain = AttenuationCulling::calcCullingGainByCurve(distance, distanceCurve);
    }
    if (cullingGain == 0.0f) {
        result->mute();
        if (debuggerResult)
            *debuggerResult = DebuggerResult::CulledByDistance;
        return false;
    }

    if (auto* priority = mSetting.mAttenuator->getCurve(DistanceParamTarget::Priority)) {
        result->gain = priority->interpolate(distance);
        if (priorityDown)
            result->gain *= cullingGain;
        if (result->gain == 0.0f) {
            result->mute();
            if (debuggerResult)
                *debuggerResult = DebuggerResult::ZeroPriority;
            return false;
        }
    } else {
        result->gain = 1.0f;
    }

    distanceCurve = mSetting.mAttenuator->getCurve(DistanceParamTarget::Distance);
    result->volume = distanceCurve ? distanceCurve->interpolate(distance) : 1.0f;
    const auto* directivity = mSetting.mAttenuator->mAttenuationDirectivity;
    if (directivity && mCone) {
        sead::Vector3f position;
        listener.mMatrix.getTranslation(position);
        mCone->setActorMatrix(result->worldMatrix);
        result->coneRate = mCone->calcRate(position);
        result->volume *= directivity->calcConeReduction(result->coneRate);
    }
    result->volume *= cullingGain;
    if (sead::Mathf::abs(result->volume) <= sMinVolume) {
        result->mute();
        if (debuggerResult)
            *debuggerResult = DebuggerResult::BelowMinimumVolume;
        return false;
    }

    result->highPassFilter = 0.0f;
    if (auto* filter = mSetting.mAttenuator->getCurve(DistanceParamTarget::Filter))
        result->highPassFilter += filter->interpolate(distance);
    if (directivity && mCone)
        result->highPassFilter += directivity->calcConeFilter(result->coneRate);
    result->highPassFilter = sead::Mathf::clamp(result->highPassFilter, 0.0f, 1.0f);

    auto* envFx = mSetting.mAttenuator->getCurve(DistanceParamTarget::EnvFx);
    result->lowPassFilter = envFx ? envFx->interpolate(distance) : 0.0f;
    auto* spread = mSetting.mAttenuator->getCurve(DistanceParamTarget::Spread);
    result->spread = spread ? spread->interpolate(distance) : 0.0f;
    return true;
}

inline void SpatialCalculator::calcPan_(SpatialCalcResult* result, const Listener& listener,
                                        const sead::Vector3f& position, s32 side) {
    result->dist2D[side] = sead::Vector2f(position.x, position.z).length();
    if (listener.mIgnoreDepth)
        result->dist2D[side] *= listener.mPlanarDistanceScale;
    result->angleIdx[side] =
        result->dist2D[side] == 0.0f ?
            0 :
            s32(sead::Mathf::atan2Idx(-position.x, position.z) + sead::Mathf::cHalfRoundIdx);
}

// NON_MATCHING: The disabled path shares the copy to the second side with the panning path instead
// of storing both negative distances separately.
void SpatialCalculator::calcAngle_(SpatialCalcResult* result, const Listener& listener,
                                   bool stereo) {
    if (!result)
        return;
    if (mSetting.mSoundSourceSize > 0.0f) {
        calcAngleWithSoundSourceSize_(result, listener, stereo);
        return;
    }
    if (mSetting.isPanningEnabled()) {
        calcPan_(result, listener, result->localMatrix.getTranslation(), 0);
    } else {
        result->dist2D[0] = -1.0f;
        result->angleIdx[0] = 0;
    }
    result->dist2D[1] = result->dist2D[0];
    result->angleIdx[1] = result->angleIdx[0];
}

// NON_MATCHING: The stereo offsets use different registers and the two right-side coordinates are
// added together before the first angle lookup rather than one on either side of it.
void SpatialCalculator::calcAngleWithSoundSourceSize_(SpatialCalcResult* result,
                                                      const Listener& listener, bool stereo) {
    if (!mSetting.isPanningEnabled()) {
        result->dist2D[0] = mSetting.mSoundSourceSize;
        result->dist2D[1] = mSetting.mSoundSourceSize;
        result->angleIdx[0] = stereo ? -s32(sead::Mathf::cQuarterRoundIdx) : 0;
        result->angleIdx[1] = stereo ? s32(sead::Mathf::cQuarterRoundIdx) : 0;
        return;
    }

    sead::Vector3f position;
    result->localMatrix.getTranslation(position);
    if (mSetting.useSoundSourceSizeForPanning()) {
        const f32 distance = position.length();
        if (distance <= mSetting.mSoundSourceSize)
            position = sead::Vector3f::zero;
        else
            position *= 1.0f - mSetting.mSoundSourceSize / distance;
    }

    if (!stereo) {
        calcPan_(result, listener, position, 0);
        result->dist2D[1] = result->dist2D[0];
        result->angleIdx[1] = result->angleIdx[0];
        return;
    }

    sead::Vector3f offset;
    if (mSetting.isRotatingStereoEnabled() && position != sead::Vector3f(0.0f, 0.0f, 0.0f)) {
        offset = position.cross(sead::Vector3f::ey);
        offset.normalize();
        offset *= mSetting.mSoundSourceSize;
    } else {
        offset.set(mSetting.mSoundSourceSize, 0.0f, 0.0f);
    }
    const sead::Vector3f left = position - offset;
    const sead::Vector3f right = position + offset;
    calcPan_(result, listener, left, 0);
    calcPan_(result, listener, right, 1);
}

// NON_MATCHING: The local Z coordinate and distance are loaded earlier, changing register
// allocation in the two projections but not the order of their dot products or the pitch limits.
void SpatialCalculator::calcDoppler_(SpatialCalcResult* result, const Listener& listener) {
    if (!result)
        return;
    if (mSetting.mDopplerFactor <= 0.0f || result->distance3D == 0.0f) {
        result->pitch = 1.0f;
        return;
    }
    if (!mSetting.mVelocity)
        return;
    const auto* settings = SystemAccessor::getSettings();
    if (!settings || settings->mDopplerMode == 2)
        return;
    if (settings->mDopplerMode == 1) {
        result->pitch = 1.0f;
        return;
    }

    const sead::Vector3f direction = -result->localMatrix.getTranslation();
    const f32 listenerSpeed = listener.mVelocity.dot(direction) / result->distance3D;
    const f32 sourceSpeed = mSetting.mVelocity->dot(direction) / result->distance3D;
    if (listenerSpeed == 0.0f && sourceSpeed == 0.0f) {
        result->pitch = 1.0f;
        return;
    }

    const f32 speed = settings->mSoundSpeedPerFrame;
    const f32 factor = mSetting.mDopplerFactor;
    const f32 limit = speed / factor;
    const f32 sourceTerm = factor * sead::Mathf::min(sourceSpeed, limit);
    const f32 listenerTerm = factor * sead::Mathf::min(listenerSpeed, limit);
    const f32 minPitch = settings->getDopplerPitchMin();
    const f32 maxPitch = settings->getDopplerPitchMax();
    if (listenerTerm >= speed)
        result->pitch = minPitch;
    else if (sourceTerm >= speed)
        result->pitch = maxPitch;
    else
        result->pitch =
            sead::Mathf::clamp((speed - listenerTerm) / (speed - sourceTerm), minPitch, maxPitch);
}

}  // namespace aal
