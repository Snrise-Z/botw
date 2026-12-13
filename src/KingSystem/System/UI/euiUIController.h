#pragma once

#include <controller/seadControllerWrapperBase.h>

// Declaration for the (not yet decompiled) eui UI controller that drives the on-screen cursor and
// buttons.
//
// The real class derives from sead::MaskControllerWrapper, which the sead headers in this
// repository do not declare; deriving from ControllerWrapperBase is enough for the code that
// registers the controller with the input system.

namespace eui {

class UIController : public sead::ControllerWrapperBase {
public:
    ~UIController() override;
};

}  // namespace eui
