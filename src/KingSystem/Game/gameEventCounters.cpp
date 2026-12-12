#include "KingSystem/Game/gameEventCounters.h"

#include <heap/seadHeap.h>
#include "KingSystem/Game/gameEventCounterBase.h"

namespace ksys::game {

SEAD_SINGLETON_DISPOSER_IMPL(EventCounters)

EventCounters::EventCounters() {}

EventCounters::~EventCounters() {
    for (s32 i = 0; i < mCounters.size(); ++i) {
        auto* counter = mCounters[i];
        counter->~EventCounterBase();
        if (mHeap)
            mHeap->free(counter);
    }
    mCounters.freeBuffer();

    for (s32 i = 0; i < mCounters2.size(); ++i) {
        auto* counter = mCounters2[i];
        counter->~EventCounterBase();
        if (mHeap)
            mHeap->free(counter);
    }
    mCounters2.freeBuffer();
}

}  // namespace ksys::game
