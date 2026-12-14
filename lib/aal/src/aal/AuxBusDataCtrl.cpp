#include "aal/AuxBusDataCtrl.h"

namespace aal {

void AuxBusDataCtrl::calc() {}

void AuxBusDataCtrl::stop(f32 fade_time) {}

bool AuxBusDataCtrl::execOnBusConnect() {
    return false;
}

void AuxBusDataCtrl::execOnBusDisconnect() {}

void AuxBusDataCtrl::updateBusData(s32 channel, void** buffers, s32 size, SampleFormat format,
                                   f32 gain, DeviceType device) {}

void AuxBusDataCtrl::drawInformation(sead::DrawContext* draw_context,
                                     sead::TextWriter* text_writer) const {}

}  // namespace aal
