#include "Game/Framework/frmCaptureGate.h"

#include <prim/seadScopedLock.h>

namespace uking::frm {

SEAD_SINGLETON_DISPOSER_IMPL(CaptureGate)

void CaptureGate::init() {}

bool CaptureGate::setEnabled(bool enabled) {
    auto lock = sead::makeScopedLock(mCriticalSection);
    mEnabled = enabled;
    return true;
}

}  // namespace uking::frm
