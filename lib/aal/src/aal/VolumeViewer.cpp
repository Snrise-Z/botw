#include "aal/VolumeViewer.h"

#include <heap/seadHeap.h>

#include "aal/Decibel.h"
#include "aal/Listener.h"
#include "aal/ListenerMgr.h"
#include "aal/OutputDevice.h"
#include "aal/Settings.h"
#include "aal/SystemAccessor.h"

namespace aal {

VolumeViewer::~VolumeViewer() {
    mVolumeList.clear();
    if (mHeap != nullptr) {
        mHeap->destroy();
        mHeap = nullptr;
    }
    finalizeDispInfo_();
}

void VolumeViewer::finalize() {
    mVolumeList.clear();
    if (mHeap != nullptr) {
        mHeap->destroy();
        mHeap = nullptr;
    }
    finalizeDispInfo_();
}

void VolumeViewer::finalizeDispInfo_() {
    if (mDispInfo == nullptr)
        return;

    for (s32 i = 0; i < 6; ++i) {
        DispInfo* disp_info = mDispInfo;
        if (disp_info->mEntries[i].mBuffer != nullptr)
            delete[] disp_info->mEntries[i].mBuffer;
        disp_info->mEntries[i].mBuffer = nullptr;
    }

    delete mDispInfo;
    mDispInfo = nullptr;
}

// NON_MATCHING: the compiler keeps the list cursor and the listener channel index in different
// registers and spills the channel index to the stack in the original; the stored values and the
// control flow are identical.
void VolumeViewer::calc() {
    mCriticalSection.lock();

    VolumeInfo* deferred = mDeferredList.infoOf(mDeferredList.startNode());
    VolumeInfo* const deferred_end = mDeferredList.infoOf(mDeferredList.endNode());
    while (deferred != deferred_end) {
        sead::ListNode* next = deferred->mListNode.next();
        mDeferredList.erase(deferred);
        mVolumeList.pushBack(deferred);
        deferred = mDeferredList.infoOf(next);
    }

    f32 listenerVolume = 1.0f;
    f32 channelVolume = -1.0f;
    Listener* listener = SystemAccessor::getListenerMgr()->getListener(mListenerIndex);
    if (listener != nullptr) {
        listenerVolume = listener->mVolume;
        channelVolume = listener->mChannelVolume[mListenerChannel];
    }

    VolumeInfo* const volume_end = mVolumeList.infoOf(mVolumeList.endNode());
    for (VolumeInfo* info = mVolumeList.infoOf(mVolumeList.startNode()); info != volume_end;) {
        sead::ListNode* next = info->mListNode.next();

        if (!mEnabled) {
            mVolumeList.erase(info);
            delete info;
            info = mVolumeList.infoOf(next);
            continue;
        }

        if (!info->mFixed) {
            if (info->mTimer < mTimerLimit) {
                info->mTimer += SystemAccessor::getSettings()->getFrameDelta();
            } else if (mDisplayActive) {
                info->mFiltered = filtering_(info->mName);
                info = mVolumeList.infoOf(next);
                continue;
            } else {
                mVolumeList.erase(info);
                delete info;
                info = mVolumeList.infoOf(next);
                continue;
            }
        }

        if (!mDisplayActive) {
            if (info->mUseListenerGain)
                updateTotalVolume_(info, listenerVolume, channelVolume);
            else
                updateTotalVolume_(info, 1.0f, -1.0f);
        }

        info->mFiltered = filtering_(info->mName);
        info = mVolumeList.infoOf(next);
    }

    mCriticalSection.unlock();
    sortVolumeInfos_();

    if (mDispInfo->mFlags != 0 && !mDisplayActive) {
        for (VolumeInfo* info = mVolumeList.infoOf(mVolumeList.startNode()); info != volume_end;) {
            sead::ListNode* next = info->mListNode.next();
            if (!info->mFiltered) {
                info = mVolumeList.infoOf(next);
                continue;
            }

            s32 channel;
            if (mDispInfo->mFlags & 0x2)
                channel = 1;
            else if (mDispInfo->mFlags & 0x4)
                channel = 2;
            else if (mDispInfo->mFlags & 0x8)
                channel = 3;
            else {
                info = mVolumeList.infoOf(next);
                continue;
            }

            if (info->mVolume[channel] > Decibel::toVolume(mDispInfo->mThresholds[channel])) {
                mDisplayActive = true;
                mDisplayTimer = 0.0f;
                break;
            }
            info = mVolumeList.infoOf(next);
        }
    }

    if (mDisplayTrigger) {
        mDisplayActive = true;
        mDisplayTimer = 0.0f;
        mDisplayTrigger = false;
    }

    if (mDisplayActive && mDisplayTime != 0.0f) {
        mDisplayTimer += SystemAccessor::getSettings()->getFrameDelta();
        if (mDisplayTimer >= mDisplayTime) {
            mDisplayActive = false;
            mDisplayTimer = 0.0f;
            mDisplayTrigger = true;
        }
    }
}

// NON_MATCHING: the floating-point products are associated and scheduled differently and the
// listener channel member is loaded into a stack slot by the original; the computed volumes are
// identical.
void VolumeViewer::updateTotalVolume_(VolumeInfo* info, f32 volume, f32 channel_volume) {
    f32 volume_scale = SystemAccessor::getSettings()->mVolumeScale;
    f32 device_scale = SystemAccessor::getSettings()->mOutputDevice->mVolumeScale;

    f32 product = (info->mScaleFactors[0] * info->mScaleFactors[1] * info->mScaleFactors[2]) *
                  (info->mScaleFactors[3] * info->mScaleFactors[4]) *
                  (info->mScaleFactors[5] * info->mScaleFactors[6]) * info->mScaleFactors[7];

    f32 scale8 = info->mScaleFactors[8];
    f32 scale9 = info->mScaleFactors[9];
    f32 scale10 = info->mScaleFactors[10];
    f32 scale11 = info->mScaleFactors[11];

    f32 factor = 0.0f;
    if (scale8 >= 0.0f || scale9 >= 0.0f || scale10 >= 0.0f || channel_volume >= 0.0f ||
        scale11 >= 0.0f) {
        factor = (scale8 < 0.0f ? 1.0f : scale8) * (scale9 < 0.0f ? 1.0f : scale9) *
                 (scale10 < 0.0f ? 1.0f : scale10) * (scale11 < 0.0f ? 1.0f : scale11) *
                 (channel_volume < 0.0f ? 1.0f : channel_volume);
    }

    f32 total = volume_scale * device_scale * product * factor * volume;

    info->mVolume[0] = total;
    info->mVolume[1] = info->mChannelGain[0] * total;
    info->mVolume[2] = info->mChannelGain[1] * total;
    info->mVolume[3] = info->mChannelGain[2] * total;
}

// NON_MATCHING: the string length and append helpers are inlined with different loop and cursor
// allocation; the uppercase copies and the returned filter result are identical.
bool VolumeViewer::filtering_(const sead::SafeStringBase<char>& name) const {
    if (mFilterString.getStringTop()[0] == sead::SafeStringBase<char>::cNullChar)
        return true;

    const sead::SafeStringBase<char>* source_name = &name;
    const sead::SafeStringBase<char>* source_filter = &mFilterString;
    sead::FixedSafeString<128> upperName;
    sead::FixedSafeString<128> upperFilter;
    if (!mFilterUppercased) {
        for (s32 i = 0; i < name.calcLength(); ++i) {
            char c = name[i];
            if (c >= 'a' && c <= 'z')
                c -= 0x20;
            upperName.append(c);
        }
        for (s32 i = 0; i < mFilterString.calcLength(); ++i) {
            char c = mFilterString[i];
            if (c >= 'a' && c <= 'z')
                c -= 0x20;
            upperFilter.append(c);
        }
        source_name = &upperName;
        source_filter = &upperFilter;
    }

    switch (mFilterMode) {
    case FilterMode::IncludeAny:
        return isIncludeAnyWords_(*source_name, *source_filter);
    case FilterMode::IncludeAll:
        return isIncludeAllWords_(*source_name, *source_filter);
    case FilterMode::ExcludeAny:
        return !isIncludeAnyWords_(*source_name, *source_filter);
    case FilterMode::ExcludeAll:
        return !isIncludeAllWords_(*source_name, *source_filter);
    default:
        return true;
    }
}

bool VolumeViewer::isIncludeAnyWords_(const sead::SafeStringBase<char>& name,
                                      const sead::SafeStringBase<char>& filter) const {
    const sead::SafeString delimiter = " ";
    sead::FixedSafeString<128> word;
    auto it = filter.tokenBegin(delimiter);
    const auto end = filter.tokenEnd(delimiter);
    while (end != it) {
        it.getAndForward(&word);
        if (name.findIndex(word) != -1)
            return true;
    }
    return false;
}

bool VolumeViewer::isIncludeAllWords_(const sead::SafeStringBase<char>& name,
                                      const sead::SafeStringBase<char>& filter) const {
    const sead::SafeString delimiter = " ";
    sead::FixedSafeString<128> word;
    auto it = filter.tokenBegin(delimiter);
    const auto end = filter.tokenEnd(delimiter);
    while (end != it) {
        it.getAndForward(&word);
        if (name.findIndex(word) == -1)
            return false;
    }
    return true;
}

// NON_MATCHING: the move is performed through the protected list helpers instead of the raw node
// operations, so the element count is decremented and incremented around each relink (the net
// count is unchanged); the resulting order is identical.
void VolumeViewer::sortVolumeInfos_() {
    if (mSortMode == SortMode::Distance) {
        auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
            return a.mSortValue < b.mSortValue;
        };
        sortVolumeInfosBy_(pred, pred);
        return;
    }

    switch (mSortMode) {
    case SortMode::Value:
        if (mSortOrder) {
            auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
                return a.mSortValue > b.mSortValue;
            };
            sortVolumeInfosBy_(pred, pred);
        } else {
            auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
                return a.mSortValue < b.mSortValue;
            };
            sortVolumeInfosBy_(pred, pred);
        }
        break;
    case SortMode::Name:
        if (mSortOrder)
            sortVolumeInfosBy_([](const VolumeInfo& a,
                                  const VolumeInfo& b) { return a.mName.compare(b.mName) < 0; },
                               [](const VolumeInfo& a, const VolumeInfo& b) {
                                   return a.mName.compare(b.mName) <= 0;
                               });
        else
            sortVolumeInfosBy_([](const VolumeInfo& a,
                                  const VolumeInfo& b) { return a.mName.compare(b.mName) > 0; },
                               [](const VolumeInfo& a, const VolumeInfo& b) {
                                   return a.mName.compare(b.mName) >= 0;
                               });
        break;
    case SortMode::Channel0:
        if (mSortOrder) {
            auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
                return a.mVolume[0] < b.mVolume[0];
            };
            sortVolumeInfosBy_(pred, pred);
        } else {
            auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
                return a.mVolume[0] > b.mVolume[0];
            };
            sortVolumeInfosBy_(pred, pred);
        }
        break;
    case SortMode::Channel1:
        if (mSortOrder) {
            auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
                return a.mVolume[1] < b.mVolume[1];
            };
            sortVolumeInfosBy_(pred, pred);
        } else {
            auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
                return a.mVolume[1] > b.mVolume[1];
            };
            sortVolumeInfosBy_(pred, pred);
        }
        break;
    case SortMode::Channel2:
        if (mSortOrder) {
            auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
                return a.mVolume[2] < b.mVolume[2];
            };
            sortVolumeInfosBy_(pred, pred);
        } else {
            auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
                return a.mVolume[2] > b.mVolume[2];
            };
            sortVolumeInfosBy_(pred, pred);
        }
        break;
    case SortMode::Channel3:
        if (mSortOrder) {
            auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
                return a.mVolume[3] < b.mVolume[3];
            };
            sortVolumeInfosBy_(pred, pred);
        } else {
            auto pred = [](const VolumeInfo& a, const VolumeInfo& b) {
                return a.mVolume[3] > b.mVolume[3];
            };
            sortVolumeInfosBy_(pred, pred);
        }
        break;
    default:
        break;
    }
}

}  // namespace aal
