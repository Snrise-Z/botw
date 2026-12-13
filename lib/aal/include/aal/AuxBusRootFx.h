#pragma once

#include "aal/AuxBusDataCtrl.h"
#include "aal/BusType.h"
#include "aal/DeviceType.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class AuxBusCtrl;

/// Effect chain that is attached to an auxiliary bus.
class AuxBusRootFx {
public:
    struct CreateArg {
        u32 mOutputMode = 0;       // 0x00
        u8 mEnabled = 0;           // 0x04
        bool mIsFinalMix = false;  // 0x05
        u32 mChannelCount = 8;     // 0x08
        u32 mSampleFormat = 4;     // 0x0c
    };

    AuxBusRootFx(BusType bus_type, DeviceType device_type);
    virtual ~AuxBusRootFx();

    void initialize(const CreateArg& arg, AuxBusCtrl* ctrl, sead::Heap* heap);

    void calc();
    void clearAuxBusDataCtrl();
    void setAuxBusDataCtrl(AuxBusDataCtrl* ctrl);

private:
    u8 _08[0x1b0 - 0x08];  // 0x08 (layout not modelled yet)
};
static_assert(sizeof(AuxBusRootFx) == 0x1b0, "aal::AuxBusRootFx size mismatch");

}  // namespace aal
