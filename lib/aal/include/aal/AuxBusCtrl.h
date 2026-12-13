#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "aal/AuxBusRootFx.h"
#include "aal/BusType.h"
#include "aal/DeviceType.h"
#include "aal/NamedObj.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class AuxBusMgr;

/// Sends the mix of a single aux bus to the audio engine.
class AuxBusCtrl : public NamedObj, public sead::hostio::Node {
public:
    /// Argument for initialize().
    class CreateArg {
    public:
        /// Parameters forwarded to the bus root FX.
        using FxArg = AuxBusRootFx::CreateArg;

        AuxBusMgr* mOwner;       // 0x00
        BusType mBusType;        // 0x08
        DeviceType mDeviceType;  // 0x0c
        sead::SafeString mName;  // 0x10
        FxArg mFxArg;            // 0x20
    };

    AuxBusCtrl();
    ~AuxBusCtrl() override;

    void initialize(const CreateArg& arg, sead::Heap* heap);
    void calc();
    void setAuxBusDataCtrl(AuxBusDataCtrl* ctrl);

private:
    BusType mBusType;       // 0x20
    AuxBusMgr* mOwner;      // 0x28
    AuxBusRootFx* mRootFx;  // 0x30

    sead::PtrArrayImpl mDataCtrlArray;   // 0x38
    AuxBusDataCtrl* mDataCtrlBuffer[4];  // 0x48
    bool mIsActive;                      // 0x68
    bool _69;                            // 0x69
};
static_assert(sizeof(AuxBusCtrl) == 0x70, "aal::AuxBusCtrl size mismatch");

}  // namespace aal
