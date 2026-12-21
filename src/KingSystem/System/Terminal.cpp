#include "KingSystem/System/Terminal.h"

namespace ksys {

SEAD_SINGLETON_DISPOSER_IMPL(Terminal)

Terminal::~Terminal() {
    // The assignment is a no-op; it keeps the destructor non-trivial so that the compiler emits
    // the vtable pointer update the original destructor performs.
    mFlag = mFlag;
}

}  // namespace ksys
