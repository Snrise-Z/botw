#include "KingSystem/Game/gameEventCounterBase.h"

namespace ksys::game {

EventCounterBase::EventCounterBase() {
    mValue = 0;
    mCounters[2] = 0;
    mCounters[1] = 0;
    mCounters[0] = 0;
}

// The class has a single vtable, so clang considers the generated vtable pointer store to be dead
// and drops it. The memory barrier keeps the store so the destructor matches the original.
//
// NON_MATCHING: because of that store, the deleting destructor also writes the vtable pointer,
// whereas the original only forwards to operator delete since the object is about to be freed.
EventCounterBase::~EventCounterBase() {
#ifdef MATCHING_HACK_NX_CLANG
    asm("" ::: "memory");
#endif
}

}  // namespace ksys::game
