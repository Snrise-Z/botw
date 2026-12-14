#include "aal/SpeakerBalanceUnifierArea.h"

#include <cfloat>
#include <new>

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "aal/AttenuationCulling.h"
#include "aal/AttenuationMgr.h"
#include "aal/Attenuator.h"
#include "aal/Curve.h"
#include "aal/Interior.h"
#include "aal/InteriorSet.h"
#include "aal/Listener.h"
#include "aal/ListenerDirectivity.h"
#include "aal/Meter.h"
#include "aal/OutputDevice.h"
#include "aal/Settings.h"
#include "aal/SpeakerBalanceUnifierAreaSegment.h"
#include "aal/SpeakerBalanceUnifierMgr.h"
#include "aal/SpeakerChannelVolume.h"
#include "aal/SystemAccessor.h"
#include "aal/UnifierSpeakerBalanceTable.h"

namespace aal {

namespace {

// The table stores channel volumes on the 0..255 scale; 180.285 is the value used when no
// interior is available (255 / sqrt(2)).
constexpr f32 cSpeakerBalanceScale = 180.285f;

constexpr s32 cNumChannelVolumes = 5;

}  // namespace

SpeakerBalanceUnifierArea::SpeakerBalanceUnifierArea()
    : mAttenuator(nullptr), mSquaredRegisterCullingDistance(FLT_MAX), mInteriorNum(0),
      mSpread(0.0f), mListenerDirectivityEnabled(false) {
    for (s32 i = 0; i < cNumSegments; ++i)
        mSegments[i] = nullptr;
}

SpeakerBalanceUnifierArea::~SpeakerBalanceUnifierArea() {}

void SpeakerBalanceUnifierArea::initialize(sead::Heap* heap) {
    for (s32 i = 0; i < cNumSegments; ++i)
        mSegments[i] = new (heap, 0x20) SpeakerBalanceUnifierAreaSegment();

    for (s32 i = 0; i < cNumSegments; ++i)
        mSegments[i]->reset();
}

void SpeakerBalanceUnifierArea::reset() {
    for (s32 i = 0; i < cNumSegments; ++i)
        mSegments[i]->reset();
}

void SpeakerBalanceUnifierArea::finalize() {
    for (s32 i = 0; i < cNumSegments; ++i) {
        if (mSegments[i] != nullptr) {
            delete mSegments[i];
            mSegments[i] = nullptr;
        }
    }
}

void SpeakerBalanceUnifierArea::initParams() {
    mSquaredRegisterCullingDistance = FLT_MAX;
    mAttenuator = nullptr;
    mListenerDirectivityEnabled = false;
    mInteriorNum = 0;
    mSpread = 0.0f;
}

bool SpeakerBalanceUnifierArea::registerPosition(const sead::Vector3f& localPos,
                                                 const sead::Vector3f& anglePos) {
    const f32 squaredDistance =
        localPos.x * localPos.x + localPos.y * localPos.y + localPos.z * localPos.z;
    if (squaredDistance >= mSquaredRegisterCullingDistance)
        return false;

    const u32 angle = sead::Mathf::atan2Idx(anglePos.z, anglePos.x);
    const s32 index = static_cast<s32>((angle + 0x40000000) >> 26);

    SpeakerBalanceUnifierAreaSegment* const segment = mSegments[index];
    if (!segment->setSquaredDistanceIfNear(squaredDistance))
        return false;

    segment->mPosition.x = localPos.x;
    segment->mPosition.y = localPos.y;
    segment->mPosition.z = localPos.z;
    segment->mSquaredHorizontalDistance = localPos.x * localPos.x + localPos.z * localPos.z;
    return true;
}

// NON_MATCHING: the original spills the bounds-check indices to the stack and reloads them and
// recomputes the output buffer address of every channel, while the compiler hoists them here;
// only register allocation and the stack frame layout differ.
void SpeakerBalanceUnifierArea::calcSpeakerBalance(sead::Buffer<SpeakerChannelVolume>* volume,
                                                   f32* envFxReduction, f32* filterReduction,
                                                   f32* priorityReduction, const Listener& listener,
                                                   int numDevices, f32* reductionVolumeMax) {
    SpeakerBalanceUnifierMgr* const mgr = SystemAccessor::getSpeakerBalanceUnifierMgr();
    UnifierSpeakerBalanceTable* const table = mgr->mTable;

    if (mAttenuator == nullptr)
        mAttenuator = SystemAccessor::getAttenuationMgr()->mDefaultAttenuator;

    Curve* distanceCurve = nullptr;
    Curve* spreadCurve = nullptr;
    if (mAttenuator != nullptr) {
        distanceCurve = mAttenuator->getCurve(DistanceParamTarget::Distance);
        spreadCurve = mAttenuator->getCurve(DistanceParamTarget::Spread);
    }

    if (reductionVolumeMax != nullptr)
        *reductionVolumeMax = 0.0f;

    f32 interiorSpread = 0.0f;
    s32 interior = 0;
    for (s32 i = 0; i < numDevices; ++i) {
        interior = (mInteriorNum < table->mNumInteriorReady) ? mInteriorNum : 0;

        Settings* const settings = SystemAccessor::getSettings();
        interiorSpread = 0.0f;
        if (settings->mOutputDevice != nullptr &&
            settings->mOutputDevice->mInteriorSet != nullptr) {
            Interior* const interiorObj =
                settings->mOutputDevice->mInteriorSet->getInterior(interior);
            if (interiorObj != nullptr)
                interiorSpread = interiorObj->mSpread;
        }
    }

    f32 nearestDistance = FLT_MAX;
    for (s32 i = 0; i < cNumSegments; ++i) {
        SpeakerBalanceUnifierAreaSegment* const segment = mSegments[i];
        if (!segment->mSet)
            continue;

        f32 distance = Meter::toMeter(sead::Mathf::sqrt(segment->mSquaredDistance));
        f32 horizontalDistance = sead::Mathf::sqrt(segment->mSquaredHorizontalDistance);

        f32 gain;
        f32 spread;
        if (mAttenuator == nullptr) {
            nearestDistance = sead::Mathf::min(nearestDistance, distance);
            gain = 1.0f;
            spread = 0.0f;
        } else {
            if (mAttenuator->mListenerDirectivityEnabled || mListenerDirectivityEnabled) {
                const f32 rate = listener.mDirectivity.calcDistRateLocal(segment->mPosition);
                distance *= rate;
                horizontalDistance *= rate;
            }
            nearestDistance = sead::Mathf::min(nearestDistance, distance);

            f32 curveGain = 1.0f;
            if (distanceCurve != nullptr)
                curveGain = distanceCurve->interpolate(distance);

            f32 cullingGain;
            if (mAttenuator->mAttenuationCulling != nullptr) {
                cullingGain =
                    mAttenuator->mAttenuationCulling->calcCullingGain(distance, distanceCurve);
            } else if (distanceCurve != nullptr) {
                cullingGain = AttenuationCulling::calcCullingGainByCurve(distance, distanceCurve);
            } else {
                cullingGain = 1.0f;
            }

            gain = curveGain * cullingGain;

            spread = 0.0f;
            if (spreadCurve != nullptr)
                spread = spreadCurve->interpolate(distance);
        }

        if (reductionVolumeMax != nullptr)
            *reductionVolumeMax = sead::Mathf::max(*reductionVolumeMax, gain);

        const f32 scale = gain * cSpeakerBalanceScale;
        for (s32 device = 0; device < numDevices; ++device) {
            if ((static_cast<u8>(mgr->mInteriorNum) & (1 << device)) == 0)
                continue;

            SpeakerChannelVolume local = {};
            const f32 interiorSize = mgr->mInteriorSizeTable[interior];
            if (interiorSize != 0.0f) {
                f32 base = spread + mSpread;
                f32 ratio;
                if (horizontalDistance >= interiorSize) {
                    ratio = 0.0f;
                } else {
                    const f32 relative = horizontalDistance / interiorSize;
                    if (base >= 0.0f) {
                        ratio = 1.0f - relative;
                    } else {
                        f32 ratio2;
                        if (base + 1.0f > 0.0f)
                            ratio2 = relative / (base + 1.0f);
                        else
                            ratio2 = 1.0f;
                        ratio = 1.0f - ratio2;
                        base = 0.0f;
                    }
                }

                const f32 mixed = sead::Mathf::max(ratio, base);
                const f32 finalSpread = interiorSpread > 0.0f ?
                                            interiorSpread + (1.0f - interiorSpread) * mixed :
                                            mixed;

                if (finalSpread <= 0.0f) {
                    table->getSpeakerBalanceU8Range(&local, i, static_cast<DeviceType>(device),
                                                    interior);
                } else {
                    table->getSpeakerBalanceU8RangeWithSpread(
                        &local, i, static_cast<DeviceType>(device), interior,
                        sead::Mathf::min(finalSpread, 1.0f));
                }

                for (s32 j = 0; j < cNumChannelVolumes; ++j)
                    local.mVolume[j] *= gain;
            } else {
                local.mVolume[0] = scale;
                local.mVolume[1] = scale;
            }

            SpeakerChannelVolume& out = (*volume)[device];
            out.mVolume[0] = sead::Mathf::max(out.mVolume[0], local.mVolume[0]);
            out.mVolume[1] = sead::Mathf::max(out.mVolume[1], local.mVolume[1]);
            out.mVolume[2] = sead::Mathf::max(out.mVolume[2], local.mVolume[2]);
            out.mVolume[3] = sead::Mathf::max(out.mVolume[3], local.mVolume[3]);
            out.mVolume[4] = sead::Mathf::max(out.mVolume[4], local.mVolume[4]);
        }
    }

    calcAttenuationExceptVolume_(envFxReduction, filterReduction, priorityReduction,
                                 nearestDistance);
}

void SpeakerBalanceUnifierArea::setAttenuator(Attenuator* attenuator) {
    mAttenuator = attenuator;
}

// NON_MATCHING: the original spills the bounds-check index to the stack and reloads it, which
// also changes the stack frame layout; the number of curve look-ups and all stored values are
// identical.
void SpeakerBalanceUnifierArea::calcAttenuationExceptVolume_(f32* envFxReduction,
                                                             f32* filterReduction,
                                                             f32* priorityReduction,
                                                             f32 distance) const {
    if (distance == FLT_MAX || mAttenuator == nullptr) {
        *envFxReduction = 0.0f;
        *filterReduction = 0.0f;
        *priorityReduction = 0.0f;
        return;
    }

    f32 envFx = 0.0f;
    Curve* const envFxCurve = mAttenuator->getCurve(DistanceParamTarget::EnvFx);
    if (envFxCurve != nullptr)
        envFx = envFxCurve->interpolate(distance);
    *envFxReduction = envFx;

    f32 filter = 0.0f;
    Curve* const filterCurve = mAttenuator->getCurve(DistanceParamTarget::Filter);
    if (filterCurve != nullptr)
        filter = filterCurve->interpolate(distance);
    *filterReduction = filter;

    f32 priority = 1.0f;
    Curve* const priorityCurve = mAttenuator->getCurve(DistanceParamTarget::Priority);
    if (priorityCurve != nullptr)
        priority = priorityCurve->interpolate(distance);
    *priorityReduction = priority;

    AttenuationCulling* const culling = mAttenuator->mAttenuationCulling;
    if (culling != nullptr && culling->mPriorityDownEnabled)
        *priorityReduction *= culling->calcCullingGain(
            distance, mAttenuator->getCurve(DistanceParamTarget::Distance));
}

void SpeakerBalanceUnifierArea::setRegisterCullingDistance(f32 distance) {
    f32 squaredDistance;
    if (distance == 0.0f) {
        squaredDistance = FLT_MAX;
    } else {
        const f32 length = Meter::toLength(distance);
        squaredDistance = length * length;
    }
    mSquaredRegisterCullingDistance = squaredDistance;
}

void SpeakerBalanceUnifierArea::setInteriorNum(int num) {
    if (num >= 0)
        mInteriorNum = num;
}

void SpeakerBalanceUnifierArea::setSpread(f32 spread) {
    mSpread = spread;
}

}  // namespace aal
