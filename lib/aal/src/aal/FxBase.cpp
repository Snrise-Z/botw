#include "aal/FxBase.h"

namespace aal {

void FxBase::calc() {
    calcImpl_();
    AuxBusDataSerialCtrl::calc();
}

bool FxBase::execOnBusConnect() {
    if (!execOnBusConnectImpl_())
        return false;

    return AuxBusDataSerialCtrl::execOnBusConnect();
}

void FxBase::execOnBusDisconnect() {
    execOnBusDisconnectImpl_();
    AuxBusDataSerialCtrl::execOnBusDisconnect();
}

// NON_MATCHING: the compiler keeps the sample format argument in a narrower register instead of
// zero-extending it to a full register before the virtual call; the values passed are identical.
void FxBase::updateBusData(s32 channel, void** buffers, s32 size, SampleFormat format, f32 gain,
                           DeviceType device) {
    updateBusDataImpl_(channel, buffers, size, format, gain, device);
    AuxBusDataSerialCtrl::updateBusData(channel, buffers, size, format, gain, device);
}

}  // namespace aal
