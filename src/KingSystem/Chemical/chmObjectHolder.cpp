#include "KingSystem/Chemical/chmObjectHolder.h"

namespace ksys::chm {

// NON_MATCHING: the original destructor calls a virtual hook that is inlined away, so the only
// remaining code is the store of the class vtable pointer. Calling an empty virtual here produces
// the same code; clang 4.0.1 elides the store entirely if the destructor does not perform a
// (devirtualised) virtual call.
ObjectHolder::~ObjectHolder() {
    m4();
}

}  // namespace ksys::chm
