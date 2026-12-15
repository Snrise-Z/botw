/**
 * @file Window.h
 * @brief Window pane.
 */

#pragma once

#include <nn/ui2d/ui2d_Pane.h>
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {

class ResWindow;

/// A pane that draws a window frame.
class Window : public Pane {
public:
    Window();
    ~Window() override;

    NN_RUNTIME_TYPEINFO(Pane)

    void Calculate(DrawInfo& draw_info, CalculateContext& context, bool arg) override;
    void DrawSelf(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer) override;

    u8 _e0[2];  // 0xe0
    /// The thickness of the four sides of the window frame, used to size the pane around text.
    u16 mFrameLeft;        // 0xe2
    u16 mFrameRight;       // 0xe4
    u16 mFrameTop;         // 0xe6
    u16 mFrameBottom;      // 0xe8
    u8 _ea[0x110 - 0xea];  // 0xea
    /// How the window frame is laid out (see Window::InitializeSize).
    u8 mFrameType;           // 0x110
    u8 _111[0x138 - 0x111];  // 0x111
};
KSYS_CHECK_SIZE_NX150(Window, 0x138);

}  // namespace nn::ui2d
