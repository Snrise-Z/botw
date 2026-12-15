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

    u8 _e0[0x138 - 0xe0];  // 0xe0
};
KSYS_CHECK_SIZE_NX150(Window, 0x140);

}  // namespace nn::ui2d
