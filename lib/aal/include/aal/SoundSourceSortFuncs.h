#pragma once

#include <basis/seadTypes.h>

namespace aal {

class SoundSource;

/// Comparison predicates used to order sound-source request lists by priority.
class SoundSourceSortFuncs {
public:
    static s32 comparePriority(const SoundSource* lhs, const SoundSource* rhs);
    static s32 comparePriorityIgnoreStopOrVirtual(const SoundSource* lhs, const SoundSource* rhs);
    static s32 compareEarlierPriority(const SoundSource* lhs, const SoundSource* rhs);
    static s32 compareLaterPriority(const SoundSource* lhs, const SoundSource* rhs);
    static s32 comparePriorityEarlier(const SoundSource* lhs, const SoundSource* rhs);
    static s32 comparePriorityLater(const SoundSource* lhs, const SoundSource* rhs);
    static s32 compareEarlierPriorityIgnoreStopOrVirtual(const SoundSource* lhs,
                                                         const SoundSource* rhs);
    static s32 compareLaterPriorityIgnoreStopOrVirtual(const SoundSource* lhs,
                                                       const SoundSource* rhs);
    static s32 comparePriorityEarlierIgnoreStopOrVirtual(const SoundSource* lhs,
                                                         const SoundSource* rhs);
    static s32 comparePriorityLaterIgnoreStopOrVirtual(const SoundSource* lhs,
                                                       const SoundSource* rhs);

private:
    /// Quantises the source's aggregated priority to the integer the sort predicates order by.
    static s32 getPriority(const SoundSource* source);

    /// Like getPriority(), but sources that are stopping/stopped or virtualised are treated as
    /// having priority 0.
    static s32 getPriorityIgnoreStopOrVirtual(const SoundSource* source);
};

}  // namespace aal
