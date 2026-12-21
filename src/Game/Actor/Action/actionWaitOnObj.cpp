#include "Game/Actor/Action/actionWaitOnObj.h"

namespace uking::action {

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
WaitOnObj::~WaitOnObj() {
    mASName_s.~SafeStringBase();
}

bool WaitOnObj::init_(sead::Heap* heap) {
    return StopOnObj::init_(heap);
}

void WaitOnObj::leave_() {
    StopOnObj::leave_();
}

}  // namespace uking::action
