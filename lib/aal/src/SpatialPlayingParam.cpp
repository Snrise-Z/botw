#include "aal/SpatialPlayingParam.h"

#include <cfloat>
#include <new>

#include <basis/seadNew.h>
#include <heap/seadHeap.h>

#include "aal/ListenerMgr.h"
#include "aal/SpatialCalcResult.h"
#include "aal/SystemAccessor.h"

namespace aal {

// NON_MATCHING: the compiler schedules the member stores in a slightly different order
// (the active flag is zeroed a few instructions later); the constructed object is identical.
SpatialPlayingParam::SpatialPlayingParam() {
    mActive = false;
    mArray = nullptr;
    mMinLowPassFilter = FLT_MAX;
    mMaxPitch = 1.0f;
    mMaxGain = 0.0f;
    mNum = 0;
    mCapacity = 0;
    mMinHighPassFilter = FLT_MAX;
}

SpatialPlayingParam::~SpatialPlayingParam() {
    finalize();
}

void SpatialPlayingParam::clear() {
    mMinLowPassFilter = FLT_MAX;
    mMaxPitch = 1.0f;
    mMinHighPassFilter = FLT_MAX;
    mMaxGain = 0.0f;
    mNum = 0;

    for (s32 i = 0; i < mCapacity; i++) {
        ListenerParam& param = *getListenerParam(i);
        param.listenerIndex = -1;
        param.volume = 0.0f;
        param.dist2D[0] = 0.0f;
        param.dist2D[1] = 0.0f;
        param.angleIdx[0] = 0;
        param.angleIdx[1] = 0;
        param.spread = 0.0f;
    }
}

void SpatialPlayingParam::reset() {
    clear();
}

void SpatialPlayingParam::activate() {
    clear();
    mActive = true;
}

void SpatialPlayingParam::finalize() {
    if (mArray != nullptr) {
        delete[] mArray;
        mArray = nullptr;
        mCapacity = 0;
    }
}

void SpatialPlayingParam::initialize(sead::Heap* heap) {
    if (mArray == nullptr) {
        const s32 listenerNumMax = SystemAccessor::getListenerMgr()->getListenerNumMax();
        if (listenerNumMax > 0) {
            ListenerParam* buffer = new (heap, 8, std::nothrow) ListenerParam[listenerNumMax];
            if (buffer != nullptr) {
                ListenerParam* param = buffer;
                ListenerParam* const end = buffer + listenerNumMax;
                // listenerNumMax is positive here, so the range is never empty.
                do {
                    param->listenerIndex = -1;
                    param->volume = 0.0f;
                    param->dist2D[0] = 0.0f;
                    param->dist2D[1] = 0.0f;
                    param->angleIdx[0] = 0;
                    param->angleIdx[1] = 0;
                    param->spread = 0.0f;
                    ++param;
                } while (param != end);
                mCapacity = listenerNumMax;
                mArray = buffer;
            }
        }
    }

    mActive = false;
}

void SpatialPlayingParam::aggregate(s32 listenerIndex, const SpatialCalcResult& result) {
    if (mArray == nullptr)
        return;
    if (mNum >= mCapacity)
        return;

    if (result.lowPassFilter < mMinLowPassFilter)
        mMinLowPassFilter = result.lowPassFilter;
    if (result.pitch > mMaxPitch)
        mMaxPitch = result.pitch;
    if (result.highPassFilter < mMinHighPassFilter)
        mMinHighPassFilter = result.highPassFilter;
    if (result.gain > mMaxGain)
        mMaxGain = result.gain;

    getListenerParam(mNum)->listenerIndex = listenerIndex;
    getListenerParam(mNum)->volume = result.volume;
    getListenerParam(mNum)->spread = result.spread;
    getListenerParam(mNum)->dist2D[0] = result.dist2D[0];
    getListenerParam(mNum)->angleIdx[0] = result.angleIdx[0];
    getListenerParam(mNum)->dist2D[1] = result.dist2D[1];
    getListenerParam(mNum)->angleIdx[1] = result.angleIdx[1];
    mNum++;
}

s32 SpatialPlayingParam::getListenerIndex(s32 index) const {
    if (mArray == nullptr)
        return -1;
    if (index >= mCapacity)
        return -1;
    return getListenerParam(index)->listenerIndex;
}

f32 SpatialPlayingParam::getVolume(s32 index) const {
    if (mArray == nullptr)
        return 0.0f;
    if (index >= mCapacity)
        return 0.0f;
    return getListenerParam(index)->volume;
}

f32 SpatialPlayingParam::getDist2D(s32 index, s32 side) const {
    if (mArray == nullptr)
        return 0.0f;
    if (index >= mCapacity)
        return 0.0f;
    return getListenerParam(index)->dist2D[side];
}

s32 SpatialPlayingParam::getAngleIdx(s32 index, s32 side) const {
    if (mArray == nullptr)
        return 0;
    if (index >= mCapacity)
        return 0;
    return getListenerParam(index)->angleIdx[side];
}

f32 SpatialPlayingParam::getSpread(s32 index) const {
    if (mArray == nullptr)
        return 0.0f;
    if (index >= mCapacity)
        return 0.0f;
    return getListenerParam(index)->spread;
}

}  // namespace aal
