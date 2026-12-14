#pragma once

#include <nn/gfx/gfx_Device.h>
#include <nn/ui2d/ui2d_ControlBase.h>
#include <nn/ui2d/ui2d_ControlSrc.h>

// Declaration for the nn::ui2d control creator. The nnware headers in this repository do not
// declare it, but the eui UI library derives from it to build its own controls.

namespace nn::ui2d {

class Layout;

/// Creates the controls of a layout from their control source data. The eui UI library derives
/// from it to build its own button, cursor and gauge controls.
class ControlCreator {
public:
    virtual ~ControlCreator() {}

    virtual ControlBase* CreateControl(gfx::Device* device, Layout* layout, const ControlSrc& src);
    virtual ControlBase* CreateControlImpl_(const ControlSrc& src, Layout* layout) = 0;
};

}  // namespace nn::ui2d
