#pragma once

#include <thread/seadMutex.h>

#include "aal/AuxBusDataCtrl.h"
#include "aal/SimpleTimedFader.h"

namespace aal {

/// Chains bus data controls, handing the bus data on to the next control in the chain.
class AuxBusDataSerialCtrl : public AuxBusDataCtrl {
public:
    SEAD_RTTI_OVERRIDE(AuxBusDataSerialCtrl, AuxBusDataCtrl)

    AuxBusDataSerialCtrl();
    ~AuxBusDataSerialCtrl() override;

    void calc() override;
    void stop(f32 fade_time) override;
    bool execOnBusConnect() override;
    void execOnBusDisconnect() override;
    void updateBusData(s32 channel, void** buffers, s32 size, SampleFormat format, f32 gain,
                       DeviceType device) override;

private:
    void clearBusData_(s32 channel, void** buffers, s32 size);
    void scaleBusData_(s32 channel, void** buffers, s32 size, f32 gain);

    SimpleTimedFader mFader;  // 0x28
    sead::Mutex mMutex;       // 0x40
    bool mEnabled;            // 0x80
};
static_assert(sizeof(AuxBusDataSerialCtrl) == 0x88, "aal::AuxBusDataSerialCtrl size mismatch");

}  // namespace aal
