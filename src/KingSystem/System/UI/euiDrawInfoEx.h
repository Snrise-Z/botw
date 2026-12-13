#pragma once

#include <basis/seadTypes.h>

// Declaration for the (not yet decompiled) eui per-screen draw information type.

namespace nn::ui2d {
class DrawInfo;
class Pane;
struct Size;
}  // namespace nn::ui2d

namespace eui {

/// Per-screen draw information.
class DrawInfoEx {
public:
    struct RenderBufferInfo;
};

/// Sets up a perspective projection on the given draw info.
void SetupDrawInfoPerspective(nn::ui2d::DrawInfo* draw_info, const nn::ui2d::Size& size, f32 fov);

/// Sets up an orthographic projection on the given draw info.
void SetupDrawInfoOrtho(nn::ui2d::DrawInfo* draw_info, const nn::ui2d::Size& size);

}  // namespace eui
