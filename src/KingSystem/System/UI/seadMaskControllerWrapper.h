#pragma once

// Declaration for the sead controller wrapper that masks controller input. The sead headers in
// this repository do not declare it, but the decompiled eui controller derives from it.

#include <controller/seadControllerWrapperBase.h>
#include <hostio/seadHostIONode.h>

namespace sead {

class MaskControllerWrapper : public ControllerWrapperBase, public hostio::Node {
    SEAD_RTTI_OVERRIDE(MaskControllerWrapper, ControllerWrapperBase)

public:
    MaskControllerWrapper();
    ~MaskControllerWrapper() override = default;

    void calc(u32 prev_hold, bool prev_pointer_on) override;
};

}  // namespace sead
