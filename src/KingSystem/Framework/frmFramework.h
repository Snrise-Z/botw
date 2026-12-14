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

    // The remaining virtuals have not been decompiled yet; only m42 (the frame rate) is used.
    virtual void m38();
    virtual void m39();
    virtual void m40_null();
    virtual void m41();
    /// The frame rate, in frames per second.
    virtual f32 m42();

    /* 0x20c */ u8 _20c[0x6c];
    /* 0x278 */ nn::oe::OperationMode mOperationMode;
};

}  // namespace ksys::frm
