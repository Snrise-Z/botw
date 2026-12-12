#include "KingSystem/System/GameToolBase.h"

namespace ksys {

// The class has a single vtable, so clang considers the vtable pointer store to be dead and drops
// it. The memory barrier keeps the store so the D1 destructor matches the original.
// NON_MATCHING: the deleting destructor also inlines that store, whereas the original drops it
// because the object is about to be freed (codegen-only difference; D1 matches exactly).
GameToolBase::~GameToolBase() {
#ifdef MATCHING_HACK_NX_CLANG
    asm("" ::: "memory");
#endif
}

}  // namespace ksys
