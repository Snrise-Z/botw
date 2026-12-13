#pragma once

#include "aal/AuxBusDataCtrl.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

enum class BusType : s32;

class AuxBusCtrl;

/// Effect chain that is attached to an auxiliary bus.
class AuxBusRootFx {
public:
    struct CreateArg {
        u32 _00;   // 0x00
        bool _04;  // 0x04
        bool _05;  // 0x05
        u32 _08;   // 0x08
        u32 _0c;   // 0x0c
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
