/**
 * @file Picture.h
 * @brief Picture pane.
 */

#pragma once

#include <nn/ui2d/ui2d_Pane.h>
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {

class ResPicture;

/// A pane that draws a picture.
class Picture : public Pane {
public:
    Picture();
    ~Picture() override;

    NN_RUNTIME_TYPEINFO(Pane)

    void Calculate(DrawInfo& draw_info, CalculateContext& context, bool arg) override;
    void DrawSelf(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer) override;

    u8 _e0[0x108 - 0xe0];  // 0xe0
};
KSYS_CHECK_SIZE_NX150(Picture, 0x110);

}  // namespace nn::ui2d
