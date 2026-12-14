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
    /// Lifecycle of the data this control feeds to a bus.
    enum class State : s32 {
        None = 0,
        Attached = 1,
        Connected = 2,
        Stopping = 3,
        Stopped = 4,
    };

    SEAD_RTTI_BASE(AuxBusDataCtrl)

    virtual ~AuxBusDataCtrl() = default;

    virtual void calc();
    virtual void stop(f32 fade_time);
    virtual bool execOnBusConnect();
    virtual void execOnBusDisconnect();
    virtual void updateBusData(s32 channel, void** buffers, s32 size, SampleFormat format, f32 gain,
                               DeviceType device);
    virtual void drawInformation(sead::DrawContext* draw_context,
                                 sead::TextWriter* text_writer) const;

    State mState = State::None;              // 0x08
    bool mIsConnected = false;               // 0x0c
    AuxBusDataCtrl* mNext = nullptr;         // 0x10
    bool mPendingSwap = false;               // 0x18
    AuxBusDataCtrl* mPendingNext = nullptr;  // 0x20
};
static_assert(sizeof(AuxBusDataCtrl) == 0x28, "aal::AuxBusDataCtrl size mismatch");

}  // namespace aal
