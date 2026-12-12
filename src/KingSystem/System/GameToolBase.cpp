#include "KingSystem/System/GameToolBase.h"

namespace ksys {

// The class has a single vtable, so clang considers the generated vtable pointer store to be dead
// and drops it. The memory barrier keeps the store so the destructor matches the original.
// The deleting destructor (dtorDelete) inlines the same store, whereas the original drops it
// because the object is about to be freed, so that function is left undecompiled in the list.
GameToolBase::~GameToolBase() {
#ifdef MATCHING_HACK_NX_CLANG
    asm("" ::: "memory");
#endif
}

}  // namespace ksys
