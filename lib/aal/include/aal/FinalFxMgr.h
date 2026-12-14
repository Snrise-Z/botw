#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

#include "aal/DeviceType.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class FinalFxCtrl;

/// Manages the final FX control objects of every output device.
class FinalFxMgr {
public:
    FinalFxMgr();
    ~FinalFxMgr();

    void initialize(sead::Heap* heap);
    void calc();
    void finalize();

    void removeFinalFxCtrl(DeviceType device);

private:
    FinalFxCtrl** mCtrls;  // 0x00
    f32 mSampleRate;       // 0x08

    static FinalFxMgr* sInstance;
};
KSYS_CHECK_SIZE_NX150(FinalFxMgr, 0x10);

}  // namespace aal
