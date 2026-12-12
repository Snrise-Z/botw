#include "KingSystem/System/GameToolBase.h"

namespace ksys {

GameToolBase::~GameToolBase() {
#ifdef MATCHING_HACK_NX_CLANG
    // The class has a single vtable, so clang considers the vtable pointer store to be dead and
    // drops it. The memory barrier keeps it, matching the original.
    asm("" ::: "memory");
#endif
}

}  // namespace ksys
