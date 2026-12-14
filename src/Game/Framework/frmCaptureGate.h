#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace uking::frm {

class CaptureGate {
    SEAD_SINGLETON_DISPOSER(CaptureGate)

public:
    CaptureGate() = default;

    void init();
    bool setEnabled(bool enabled);

private:
    bool mEnabled = true;                    // 0x20
    bool mIsInitialized = true;              // 0x21
    sead::CriticalSection mCriticalSection;  // 0x28
};
KSYS_CHECK_SIZE_NX150(CaptureGate, 0x68);

}  // namespace uking::frm
