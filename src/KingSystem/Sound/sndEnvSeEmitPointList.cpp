#include "KingSystem/Sound/sndEnvSeEmitPointList.h"

#include <iterator>
#include <prim/seadScopedLock.h>

#include "KingSystem/Sound/sndEnvSeEmitPoint.h"

namespace ksys::snd {

EnvSeEmitPointList::~EnvSeEmitPointList() {
    for (auto& list : mLists)
        list.clear();
}

// NON_MATCHING: the null and out-of-range branches share an early return that the compiler
// places after the unlock path instead of before the lock.
void EnvSeEmitPointList::remove(EnvSeEmitPoint* point) {
    if (!point)
        return;
    const s32 kind = s32(point->mKind);
    if (kind < 0 || kind >= s32(std::size(mLists)))
        return;

    sead::ScopedLock<sead::CriticalSection> lock(&mLock);
    auto& list = mLists[kind];
    if (list.indexOf(point) >= 0) {
        point->mListFlag = false;
        list.erase(point);
    }
}

// NON_MATCHING: OffsetList inserts before the first displaced point rather than after its
// predecessor. The public erase/insert pair also updates the count while the lock is held.
void EnvSeEmitPointList::sortByDistance(sead::OffsetList<EnvSeEmitPoint>* list) {
    for (auto& point : *list)
        point.updateListenerDistance();
    if (list->size() < 2)
        return;

    // Preserve the previous rank of equidistant points at the culling boundary.
    auto* point = list->nth(1);
    while (point) {
        auto* next = list->next(point);
        auto* before = point;
        while (auto* prev = list->prev(before)) {
            if (prev->mListenerDistance <= point->mListenerDistance)
                break;
            before = prev;
        }
        if (before != point) {
            list->erase(point);
            list->insertBefore(before, point);
        }
        point = next;
    }
}

}  // namespace ksys::snd
