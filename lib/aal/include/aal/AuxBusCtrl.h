#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include "aal/AuxBusDataCtrl.h"
#include "aal/NamedObj.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class AuxBusRootFx;

/// Controls an auxiliary bus and the FX chain attached to it.
class AuxBusCtrl : public NamedObj, public sead::hostio::Node {
public:
    struct CreateArg;

    AuxBusCtrl();
    ~AuxBusCtrl() override;

    void initialize(const CreateArg& arg, sead::Heap* heap);
    void calc();
    void setAuxBusDataCtrl(AuxBusDataCtrl* ctrl);

private:
    s32 mBusType;               // 0x20
    u64 _28;                    // 0x28
    AuxBusRootFx* mRootFx;      // 0x30
    sead::PtrArrayImpl mArray;  // 0x38
    void* mArrayBuffer[4];      // 0x48
    bool mIsActive;             // 0x68
    bool _69;                   // 0x69
};
static_assert(sizeof(AuxBusCtrl) == 0x70, "aal::AuxBusCtrl size mismatch");

}  // namespace aal
