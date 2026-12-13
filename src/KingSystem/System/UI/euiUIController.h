#pragma once

#include <controller/seadControllerWrapperBase.h>

// Declarations for the (not yet decompiled) eui UI controller that drives the on-screen cursor
// and buttons, and the sead wrapper class it derives from (which the sead headers in this
// repository do not declare).

namespace sead {

class MaskControllerWrapper : public ControllerWrapperBase {
public:
    MaskControllerWrapper();
    ~MaskControllerWrapper() override;
};

}  // namespace sead

namespace eui {

class UIController : public sead::MaskControllerWrapper {
public:
    ~UIController() override;
};

}  // namespace eui
