#include "aal/SoundSourceSortFuncs.h"

#include "aal/SoundSource.h"

namespace aal {

s32 SoundSourceSortFuncs::getPriority(const SoundSource* source) {
    return static_cast<s32>(source->getAggregatedPriority() * 255.0f);
}

s32 SoundSourceSortFuncs::getPriorityIgnoreStopOrVirtual(const SoundSource* source) {
    if (source->mState >= SoundSource::State::Stopping &&
        source->mState <= SoundSource::State::Stopped)
        return 0;
    if (source->isVirtualized())
        return 0;
    return getPriority(source);
}

s32 SoundSourceSortFuncs::comparePriority(const SoundSource* lhs, const SoundSource* rhs) {
    if (lhs == nullptr || rhs == nullptr)
        return 0;
    s32 lhs_priority = getPriority(lhs);
    s32 rhs_priority = getPriority(rhs);
    return rhs_priority - lhs_priority;
}

s32 SoundSourceSortFuncs::comparePriorityIgnoreStopOrVirtual(const SoundSource* lhs,
                                                             const SoundSource* rhs) {
    if (lhs == nullptr || rhs == nullptr)
        return 0;
    s32 lhs_priority = getPriorityIgnoreStopOrVirtual(lhs);
    s32 rhs_priority = getPriorityIgnoreStopOrVirtual(rhs);
    return rhs_priority - lhs_priority;
}

s32 SoundSourceSortFuncs::compareEarlierPriority(const SoundSource* lhs, const SoundSource* rhs) {
    if (lhs == nullptr || rhs == nullptr)
        return 0;
    if (lhs->mPlayingTime < rhs->mPlayingTime)
        return 1;
    if (lhs->mPlayingTime > rhs->mPlayingTime)
        return -1;
    s32 lhs_priority = getPriority(lhs);
    s32 rhs_priority = getPriority(rhs);
    return rhs_priority - lhs_priority;
}

s32 SoundSourceSortFuncs::compareLaterPriority(const SoundSource* lhs, const SoundSource* rhs) {
    if (lhs == nullptr || rhs == nullptr)
        return 0;
    if (lhs->mPlayingTime > rhs->mPlayingTime)
        return 1;
    if (lhs->mPlayingTime < rhs->mPlayingTime)
        return -1;
    s32 lhs_priority = getPriority(lhs);
    s32 rhs_priority = getPriority(rhs);
    return rhs_priority - lhs_priority;
}

s32 SoundSourceSortFuncs::comparePriorityEarlier(const SoundSource* lhs, const SoundSource* rhs) {
    if (lhs == nullptr || rhs == nullptr)
        return 0;
    s32 lhs_priority = getPriority(lhs);
    s32 rhs_priority = getPriority(rhs);
    s32 diff = rhs_priority - lhs_priority;
    if (diff != 0)
        return diff;
    return lhs->mPlayingTime < rhs->mPlayingTime ? 1 :
                                                   (lhs->mPlayingTime > rhs->mPlayingTime ? -1 : 0);
}

s32 SoundSourceSortFuncs::comparePriorityLater(const SoundSource* lhs, const SoundSource* rhs) {
    if (lhs == nullptr || rhs == nullptr)
        return 0;
    s32 lhs_priority = getPriority(lhs);
    s32 rhs_priority = getPriority(rhs);
    s32 diff = rhs_priority - lhs_priority;
    if (diff != 0)
        return diff;
    return lhs->mPlayingTime > rhs->mPlayingTime ? 1 :
                                                   (lhs->mPlayingTime < rhs->mPlayingTime ? -1 : 0);
}

s32 SoundSourceSortFuncs::compareEarlierPriorityIgnoreStopOrVirtual(const SoundSource* lhs,
                                                                    const SoundSource* rhs) {
    if (lhs == nullptr || rhs == nullptr)
        return 0;
    if (lhs->mPlayingTime < rhs->mPlayingTime)
        return 1;
    if (lhs->mPlayingTime > rhs->mPlayingTime)
        return -1;
    s32 lhs_priority = getPriorityIgnoreStopOrVirtual(lhs);
    s32 rhs_priority = getPriorityIgnoreStopOrVirtual(rhs);
    return rhs_priority - lhs_priority;
}

s32 SoundSourceSortFuncs::compareLaterPriorityIgnoreStopOrVirtual(const SoundSource* lhs,
                                                                  const SoundSource* rhs) {
    if (lhs == nullptr || rhs == nullptr)
        return 0;
    if (lhs->mPlayingTime > rhs->mPlayingTime)
        return 1;
    if (lhs->mPlayingTime < rhs->mPlayingTime)
        return -1;
    s32 lhs_priority = getPriorityIgnoreStopOrVirtual(lhs);
    s32 rhs_priority = getPriorityIgnoreStopOrVirtual(rhs);
    return rhs_priority - lhs_priority;
}

s32 SoundSourceSortFuncs::comparePriorityEarlierIgnoreStopOrVirtual(const SoundSource* lhs,
                                                                    const SoundSource* rhs) {
    if (lhs == nullptr || rhs == nullptr)
        return 0;
    s32 lhs_priority = getPriorityIgnoreStopOrVirtual(lhs);
    s32 rhs_priority = getPriorityIgnoreStopOrVirtual(rhs);
    s32 diff = rhs_priority - lhs_priority;
    if (diff != 0)
        return diff;
    return lhs->mPlayingTime < rhs->mPlayingTime ? 1 :
                                                   (lhs->mPlayingTime > rhs->mPlayingTime ? -1 : 0);
}

s32 SoundSourceSortFuncs::comparePriorityLaterIgnoreStopOrVirtual(const SoundSource* lhs,
                                                                  const SoundSource* rhs) {
    if (lhs == nullptr || rhs == nullptr)
        return 0;
    s32 lhs_priority = getPriorityIgnoreStopOrVirtual(lhs);
    s32 rhs_priority = getPriorityIgnoreStopOrVirtual(rhs);
    s32 diff = rhs_priority - lhs_priority;
    if (diff != 0)
        return diff;
    return lhs->mPlayingTime > rhs->mPlayingTime ? 1 :
                                                   (lhs->mPlayingTime < rhs->mPlayingTime ? -1 : 0);
}

}  // namespace aal
