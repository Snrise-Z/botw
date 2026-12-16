#pragma once

#include <nn/ui2d/ui2d_Pane.h>
#include "KingSystem/Utils/Types.h"

namespace eui {

/// A pane that clips its children to a rectangle while they are drawn.
class ScissorPane : public nn::ui2d::Pane {
public:
    ScissorPane(const nn::ui2d::ResPane* res, const nn::ui2d::BuildArgSet& args);
    ScissorPane(const ScissorPane& other);
    ~ScissorPane() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    void Draw(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;
};
KSYS_CHECK_SIZE_NX150(ScissorPane, 0xe0);

}  // namespace eui
