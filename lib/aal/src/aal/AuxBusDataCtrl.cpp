#include "aal/AuxBusDataCtrl.h"

namespace aal {

void AuxBusDataCtrl::calc() {}

void AuxBusDataCtrl::stop(f32 fade_time) {}

void AuxBusDataCtrl::execOnBusConnect() {}

void AuxBusDataCtrl::execOnBusDisconnect() {}

void AuxBusDataCtrl::updateBusData(s32 channel, void** buffers, void* out, SampleFormat format,
                                   f32 gain, DeviceType device) {}

void AuxBusDataCtrl::drawInformation(sead::DrawContext* draw_context,
                                     sead::TextWriter* text_writer) const {}

}  // namespace aal
