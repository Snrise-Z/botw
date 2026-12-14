#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "aal/DeviceType.h"

namespace sead {
class DrawContext;
class TextWriter;
}  // namespace sead

namespace aal {

enum class SampleFormat : s32;

/// Common base for classes that send FX data to an aux bus.
class AuxBusDataCtrl : public sead::hostio::Node {
public:
    SEAD_RTTI_BASE(AuxBusDataCtrl)

    virtual ~AuxBusDataCtrl() = default;

    virtual void calc();
    virtual void stop(f32 fade_time);
    virtual void execOnBusConnect();
    virtual void execOnBusDisconnect();
    virtual void updateBusData(s32 channel, void** buffers, void* out, SampleFormat format,
                               f32 gain, DeviceType device);
    virtual void drawInformation(sead::DrawContext* draw_context,
                                 sead::TextWriter* text_writer) const;
};

}  // namespace aal
