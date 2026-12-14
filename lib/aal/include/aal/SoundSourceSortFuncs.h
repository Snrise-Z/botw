#pragma once

#include <basis/seadTypes.h>

namespace aal {

class SoundSource;

/// Comparison predicates used to order sound-source request lists by priority.
class SoundSourceSortFuncs {
public:
    static s32 comparePriority(const SoundSource* lhs, const SoundSource* rhs);
    static s32 comparePriorityIgnoreStopOrVirtual(const SoundSource* lhs, const SoundSource* rhs);
};

}  // namespace aal
