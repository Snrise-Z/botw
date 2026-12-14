#include "aal/FinalFxCtrl.h"

#include <prim/seadScopedLock.h>

#include "aal/FinalFxMgr.h"
#include "aal/SystemAccessor.h"

namespace aal {

FinalFxCtrl::FinalFxCtrl(DeviceType device) : mDeviceType(device) {
    mFxList.initOffset(8);
}

FinalFxCtrl::~FinalFxCtrl() {
    clearFinalFx();
}

void FinalFxCtrl::clearFinalFx() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCriticalSection);
    if (mFxList.isEmpty())
        return;

    sead::ScopedLock<sead::CriticalSection> lock2(&mCriticalSection);
    for (FxBase& fx : mFxList)
        fx.execOnBusConnect();
    mFxList.clear();

    if (FinalFxMgr* mgr = SystemAccessor::getFinalFxMgr())
        mgr->removeFinalFxCtrl(mDeviceType);
}

}  // namespace aal
