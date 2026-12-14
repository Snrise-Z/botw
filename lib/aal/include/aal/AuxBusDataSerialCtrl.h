#pragma once

#include <basis/seadTypes.h>
#include "aal/AuxBusDataCtrl.h"

namespace aal {

class AuxBusDataSerialCtrl : public AuxBusDataCtrl {
public:
    SEAD_RTTI_OVERRIDE(AuxBusDataSerialCtrl, AuxBusDataCtrl)

    virtual ~AuxBusDataSerialCtrl() = default;

    void calc() override;
    void stop(f32 fade_time) override;
    bool execOnBusConnect() override;
    void execOnBusDisconnect() override;
    void updateBusData(s32 channel, void** buffers, s32 size, SampleFormat format, f32 gain,
                       DeviceType device) override;

private:
    u8 _08[0x80];  // 0x08
};
static_assert(sizeof(AuxBusDataSerialCtrl) == 0x88, "aal::AuxBusDataSerialCtrl size mismatch");

}  // namespace aal
