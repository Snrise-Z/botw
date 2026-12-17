#include "KingSystem/Chemical/chmObjectHolder.h"

namespace ksys::chm {

// The original destructor calls a virtual hook that is inlined away, leaving only the store of the
// class vtable pointer. Calling an empty virtual here makes clang emit that store too; without a
// (devirtualised) virtual call clang elides the store entirely.
ObjectHolder::~ObjectHolder() {
    onDestroy();
}

}  // namespace ksys::chm
