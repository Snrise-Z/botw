#pragma once

#include "aal/AuxBusDataSerialCtrl.h"
#include "aal/FxInitializeArg.h"
#include "aal/FxParamSetter.h"

namespace sead {
class Heap;
namespace hostio {
class Context;
}  // namespace hostio
}  // namespace sead

namespace aal {

/// Base class for I3DL2/Onsen FX objects.
class FxBase : public AuxBusDataSerialCtrl {
public:
    SEAD_RTTI_OVERRIDE(FxBase, AuxBusDataSerialCtrl)

    void calc() override;
    bool execOnBusConnect() override;
    void execOnBusDisconnect() override;
    void updateBusData(s32 channel, void** buffers, s32 size, SampleFormat format, f32 gain,
                       DeviceType device) override;

    virtual void initialize(const FxInitializeArg& arg, const FxParamSetter& setter,
                            sead::Heap* heap) = 0;
    virtual void updateParam(const FxParamSetter& setter) = 0;
    virtual void calcImpl_() = 0;
    virtual bool execOnBusConnectImpl_() = 0;
    virtual void execOnBusDisconnectImpl_() = 0;
    virtual void updateBusDataImpl_(s32 channel, void** buffers, s32 size, SampleFormat format,
                                    f32 gain, DeviceType device) = 0;
    /// Adds the effect's state to the host I/O message of the object.
    virtual void genMessageImpl_(sead::hostio::Context* context) = 0;
};
static_assert(sizeof(FxBase) == 0x88, "aal::FxBase size mismatch");

}  // namespace aal
