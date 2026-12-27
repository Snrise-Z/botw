#pragma once
#include <basis/seadTypes.h>
#include <framework/nx/seadGameFrameworkNx.h>
#include <nn/oe.h>

namespace ksys::frm {

// FIXME: incomplete
class Framework : public sead::GameFrameworkNx {
public:
    static Framework* instance();

    // TODO: sead declares setVBlankWaitInterval as non-virtual, but the original class has it as
    // a virtual that this class overrides. It is declared here to keep the vtable layout.
    virtual void setVBlankWaitInterval(u32);

    // The following dynamic frame rate virtuals have not been decompiled yet.
    /// The target frame rate of the dynamic frame rate controller, in frames per second.
    virtual u32 getTargetFrameRate();
    /// Enables or disables the dynamic frame rate controller.
    virtual void setDynamicFrameRateEnabled(bool enabled);
    virtual void m40_null();
    /// Whether the measured frame rate is currently above the target frame rate.
    virtual bool isFrameRateAboveTarget();
    /// The measured frame rate, in frames per second.
    virtual f32 getFrameRate();

    /* 0x20c */ u8 _20c[0x6c];
    /* 0x278 */ nn::oe::OperationMode mOperationMode;

protected:
    sead::MethodTreeMgr* createMethodTreeMgr_(sead::Heap* heap) override;
};

}  // namespace ksys::frm
