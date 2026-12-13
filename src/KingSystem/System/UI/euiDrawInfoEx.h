#pragma once

// Declaration for the (not yet decompiled) eui per-screen draw information type.

namespace eui {

/// Per-screen draw information. Only the render buffer info type used by Screen::doDraw_ is
/// declared here for now.
class DrawInfoEx {
public:
    struct RenderBufferInfo;
};

}  // namespace eui
