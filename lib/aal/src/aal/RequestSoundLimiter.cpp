#include "aal/RequestSoundLimiter.h"

#include "aal/SoundGroup.h"
#include "aal/SoundSource.h"
#include "aal/SoundSourceSortFuncs.h"

namespace aal {

namespace {

template <typename Compare>
void sortSoundSourceList(sead::OffsetList<SoundSource>* list, Compare compare) {
    if (list->size() < 2)
        return;

    SoundSource* node = list->nth(1);
    while (true) {
        SoundSource* prev = list->prev(node);
        SoundSource* next = list->next(node);
        if (compare(prev, node) > 0) {
            bool at_front = false;
            while (true) {
                SoundSource* p = list->prev(prev);
                if (p == nullptr) {
                    at_front = true;
                    break;
                }
                prev = p;
                if (compare(prev, node) <= 0)
                    break;
            }

            list->erase(node);
            if (at_front)
                list->pushFront(node);
            else
                list->insertAfter(prev, node);
        }

        if (next == nullptr)
            break;
        node = next;
    }
}

}  // namespace

RequestSoundLimiter::RequestSoundLimiter()
    : mRequestSoundLimit(-1), mStartDelayCount(0), mStartDelayTime(0.0f), mVolumeRatio(1.0f),
      mPriorityRatio(1.0f), mIgnoreStopOrVirtual(false) {}

RequestSoundLimiter::~RequestSoundLimiter() {}

// NON_MATCHING: the compiler keeps every copied setting live in a register and emits one four-byte
// store per member, while the original coalesces the copies into wider stores and reloads the
// clamped members from memory; the stored values are identical.
void RequestSoundLimiter::setup(const Settings& settings) {
    mRequestSoundLimit = settings.requestSoundLimit;
    mStartDelayCount = settings.startDelayCount;
    mStartDelayTime = settings.startDelayTime;
    mVolumeRatio = settings.volumeRatio;
    mPriorityRatio = settings.priorityRatio;
    mIgnoreStopOrVirtual = settings.ignoreStopOrVirtual;

    if (mStartDelayCount < 0)
        mStartDelayCount = 0;
    if (mStartDelayTime < 0.0f)
        mStartDelayTime = 0.0f;
    if (mVolumeRatio > 1.0f || mVolumeRatio < 0.0f)
        mVolumeRatio = 1.0f;
    if (mPriorityRatio > 1.0f || mPriorityRatio < 0.0f)
        mPriorityRatio = 1.0f;
}

// NON_MATCHING: the inlined insertion sort reorders the list through the public list API, which
// also keeps the element count in sync around every relink, whereas the original relinks the nodes
// directly. The sorted order and all of the limiting behaviour are identical.
void RequestSoundLimiter::calcLimit(sead::OffsetList<SoundSource>* request_list,
                                    sead::OffsetList<SoundSource>* active_list) {
    if (mRequestSoundLimit < 0) {
        for (SoundSource& source : request_list->robustRange()) {
            if (source.mState > SoundSource::State::StartDelay) {
                request_list->erase(&source);
                if (active_list != nullptr)
                    active_list->pushBack(&source);
                else if (source.mSoundGroup != nullptr)
                    source.mSoundGroup->addToPlayingSoundSources(&source);
            }
        }
    } else if (mRequestSoundLimit == 0) {
        for (SoundSource& source : request_list->robustRange()) {
            request_list->erase(&source);
            source.stopForce();
        }
    } else {
        if (mIgnoreStopOrVirtual)
            sortSoundSourceList(request_list,
                                &SoundSourceSortFuncs::comparePriorityIgnoreStopOrVirtual);
        else
            sortSoundSourceList(request_list, &SoundSourceSortFuncs::comparePriority);

        if (active_list != nullptr) {
            s32 count = 0;
            for (SoundSource& source : request_list->robustRange()) {
                if (source.mState > SoundSource::State::StartDelay) {
                    request_list->erase(&source);
                    active_list->pushBack(&source);
                    if (++count >= mRequestSoundLimit)
                        break;
                }
            }
        } else {
            s32 count = 0;
            for (SoundSource& source : request_list->robustRange()) {
                if (source.mState > SoundSource::State::StartDelay) {
                    request_list->erase(&source);
                    if (source.mSoundGroup != nullptr)
                        source.mSoundGroup->addToPlayingSoundSources(&source);
                    if (++count >= mRequestSoundLimit)
                        break;
                }
            }
        }

        f32 delay_time = mStartDelayTime;
        f32 volume_ratio = mVolumeRatio;
        f32 priority_ratio = mPriorityRatio;
        s32 delay_count = mStartDelayCount;
        for (SoundSource& source : request_list->robustRange()) {
            SoundSource::State state = source.mState;
            if (state > SoundSource::State::StartDelay) {
                if (delay_count <= 0 || state != SoundSource::State::Playing) {
                    request_list->erase(&source);
                    source.stopForce();
                } else if (source.setStartDelayTime(delay_time)) {
                    source.mVolumeScale *= volume_ratio;
                    source.mPriorityScale *= priority_ratio;
                    --delay_count;
                    delay_time += mStartDelayTime;
                    volume_ratio *= mVolumeRatio;
                    priority_ratio *= mPriorityRatio;
                }
            }
        }
    }
}

}  // namespace aal
