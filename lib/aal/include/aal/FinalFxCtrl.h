#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <hostio/seadHostIONode.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

#include "aal/DeviceType.h"
#include "aal/FxBase.h"

namespace aal {

/// Owns the final FX chain of one output device.
class FinalFxCtrl : public sead::hostio::Node {
public:
    FinalFxCtrl(DeviceType device);
    virtual ~FinalFxCtrl();

    void clearFinalFx();

private:
    DeviceType mDeviceType;                  // 0x08
    sead::OffsetList<FxBase> mFxList;        // 0x10
    sead::CriticalSection mCriticalSection;  // 0x28
};
KSYS_CHECK_SIZE_NX150(FinalFxCtrl, 0x68);

}  // namespace aal
