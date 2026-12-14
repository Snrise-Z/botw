#include "aal/MarkerController.h"

#include "aal/AssetInfo.h"
#include "aal/AudioMetaEntry.h"
#include "aal/MarkerInfo.h"
#include "aal/SoundSource.h"

namespace aal {

MarkerController::MarkerController()
    : mSoundSource(nullptr), mMarkerInfo(nullptr), mCallback(nullptr), mMarkerOffset(0),
      mCallbackArg(nullptr), mLastSamplePos(-1), mStartSamplePos(0) {}

void MarkerController::setup(SoundSource* source) {
    reset();
    mSoundSource = source;
}

void MarkerController::reset() {
    mSoundSource = nullptr;
    mMarkerOffset = 0;
    mMarkerInfo = nullptr;
    mCallback = nullptr;
    mCallbackArg = nullptr;
    mLastSamplePos = -1;
    mStartSamplePos = 0;
}

void MarkerController::calcMarker(int samplePos, int loopCount) {
    if (mCallback == nullptr)
        return;

    if (mLastSamplePos < 0)
        mLastSamplePos = 0;

    if (samplePos == 0 && loopCount == 0) {
        mLastSamplePos = samplePos;
        return;
    }

    const AssetInfo* assetInfo = mSoundSource->getAssetInfo();
    if (assetInfo == nullptr)
        return;

    AssetInfo::LoopInfo loopInfo;
    if (!assetInfo->getLoopInfo(&loopInfo))
        return;

    MarkerInfo markerInfo;
    assetInfo->getMarkerInfo(&markerInfo);

    s32 rangeEnd;
    s32 rangeStart;
    if (mLastSamplePos == 0 && loopCount == 0) {
        if (mStartSamplePos >= 1) {
            checkMarkerInfo_(markerInfo, 0, mStartSamplePos, loopInfo, true);
            if (mMarkerInfo != nullptr)
                checkMarkerInfo_(*mMarkerInfo, 0, mStartSamplePos, loopInfo, true);
            mLastSamplePos = mStartSamplePos;
        }
        rangeEnd = assetInfo->addOffsetToPosition(samplePos, -mMarkerOffset, loopCount);
        rangeStart = mLastSamplePos;
        if (rangeEnd < rangeStart)
            rangeEnd = rangeStart;
    } else {
        rangeEnd = assetInfo->addOffsetToPosition(samplePos, -mMarkerOffset, loopCount);
        rangeStart = assetInfo->addOffsetToPosition(mLastSamplePos, -mMarkerOffset, loopCount);
    }

    checkMarkerInfo_(markerInfo, rangeStart, rangeEnd, loopInfo, false);
    if (mMarkerInfo != nullptr)
        checkMarkerInfo_(*mMarkerInfo, rangeStart, rangeEnd, loopInfo, false);

    mLastSamplePos = samplePos;
}

// NON_MATCHING: only register allocation and instruction scheduling differ; the marker state is
// kept in memory (as the original does) but the loop temporaries are allocated to different
// registers and the branch conditions are evaluated in a different order. The behavior is
// identical.
void MarkerController::checkMarkerInfo_(const MarkerInfo& info, int rangeStart, int rangeEnd,
                                        const AssetInfo::LoopInfo& loopInfo, bool isInitial) {
    if (info.mCount == 0)
        return;

    if (rangeStart > rangeEnd) {
        for (u32 i = 0; i < info.mCount; i++) {
            const AudioMetaEntry* entry = info.getMetaData(i);
            if (entry == nullptr)
                continue;

            volatile s32 state = 0;
            const s32 start = static_cast<s32>(entry->mStartPos);
            const s32 length = static_cast<s32>(entry->mLength);
            bool inRange;
            if (loopInfo.isLoop) {
                if (start < rangeStart || static_cast<s32>(loopInfo.loopEnd) < start) {
                    inRange = static_cast<s32>(loopInfo.loopStart) <= start && start < rangeEnd;
                } else {
                    inRange = true;
                }
            } else {
                inRange = start < rangeEnd && start >= rangeStart;
            }

            if (length != 0) {
                const s32 end = length + start;
                if (inRange)
                    state = 2;
                if (end > mStartSamplePos) {
                    if (loopInfo.isLoop) {
                        if ((end >= rangeStart && static_cast<s32>(loopInfo.loopEnd) >= end) ||
                            (end < rangeEnd && static_cast<s32>(loopInfo.loopStart) <= end)) {
                            state = 3;
                        }
                    } else if (end >= rangeStart && end < rangeEnd) {
                        state = 3;
                    }
                }
            } else if (inRange) {
                state = 1;
            }

            if (state == 0)
                continue;

            MarkerCallbackInfo callbackInfo;
            callbackInfo.mSoundSource = mSoundSource;
            callbackInfo.mState = state;
            callbackInfo.mMetaData = entry->mMetaData;
            callbackInfo.mName = info.getName(i);
            callbackInfo.mPosition = static_cast<s32>(info.getStartPos(i));
            if (state == 3)
                callbackInfo.mPosition += length;
            callbackInfo.mLength = entry->mLength;
            callbackInfo.mRangeEnd = rangeEnd - start;
            callbackInfo.mIsInitial = isInitial;
            mCallback(callbackInfo, mCallbackArg);
        }
        return;
    }

    for (u32 i = 0; i < info.mCount; i++) {
        const AudioMetaEntry* entry = info.getMetaData(i);
        if (entry == nullptr)
            continue;

        volatile s32 state = 0;
        const s32 start = static_cast<s32>(entry->mStartPos);
        const s32 length = static_cast<s32>(entry->mLength);
        const bool inRange = start < rangeEnd && start >= rangeStart;
        if (length != 0) {
            const s32 end = length + start;
            if (inRange)
                state = 2;
            if (end > mStartSamplePos && end < rangeEnd && end >= rangeStart)
                state = 3;
        } else if (inRange) {
            state = 1;
        }

        if (state == 0)
            continue;

        MarkerCallbackInfo callbackInfo;
        callbackInfo.mSoundSource = mSoundSource;
        callbackInfo.mState = state;
        callbackInfo.mMetaData = entry->mMetaData;
        callbackInfo.mName = info.getName(i);
        callbackInfo.mPosition = static_cast<s32>(info.getStartPos(i));
        if (state == 3)
            callbackInfo.mPosition += length;
        callbackInfo.mLength = entry->mLength;
        callbackInfo.mRangeEnd = rangeEnd - start;
        callbackInfo.mIsInitial = isInitial;
        mCallback(callbackInfo, mCallbackArg);
    }
}

void MarkerController::setMarkerCallback(MarkerCallback callback, int offset, void* userData) {
    mCallback = callback;
    mMarkerOffset = offset;
    mCallbackArg = userData;

    // Flag the sound source so it is known to have a marker callback.
    if (mSoundSource != nullptr)
        mSoundSource->mFlags |= 0x8;
}

// NON_MATCHING: only stack slot assignment and register allocation differ; the string temporaries
// and the marker table use different frame slots and the default result is materialised at a
// different point. The behavior is identical.
s32 MarkerController::getMarkerSamplePos(const sead::SafeString& name) const {
    s32 result = -1;

    const MarkerInfo* markerInfo = mMarkerInfo;
    if (markerInfo != nullptr && markerInfo->mCount != 0) {
        for (u32 i = 0; i < markerInfo->mCount; i++) {
            if (name == markerInfo->getName(i)) {
                result = static_cast<s32>(markerInfo->getStartPos(i));
                if (result >= 0)
                    return result;
                break;
            }
        }
    }

    const AssetInfo* assetInfo = mSoundSource->getAssetInfo();
    if (assetInfo != nullptr) {
        MarkerInfo assetMarkerInfo;
        if (assetInfo->getMarkerInfo(&assetMarkerInfo)) {
            if (assetMarkerInfo.mCount == 0) {
                result = -1;
            } else {
                for (u32 i = 0; i < assetMarkerInfo.mCount; i++) {
                    if (name == assetMarkerInfo.getName(i))
                        return static_cast<s32>(assetMarkerInfo.getStartPos(i));
                }
            }
        }
    }

    return result;
}

}  // namespace aal
