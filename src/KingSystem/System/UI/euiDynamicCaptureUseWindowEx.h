#pragma once

#include "KingSystem/System/UI/euiDynamicCapturePane.h"
#include "KingSystem/System/UI/euiWindowEx.h"

namespace eui {

/// A window that applies a dynamically captured texture to one of its materials.
class DynamicCaptureUseWindowEx : public WindowEx {
public:
    DynamicCaptureUseWindowEx(const nn::ui2d::ResWindow* res, const nn::ui2d::ResWindow* res2,
                              const nn::ui2d::BuildArgSet& args);
    DynamicCaptureUseWindowEx(const DynamicCaptureUseWindowEx& other);
    ~DynamicCaptureUseWindowEx() override;

    NN_RUNTIME_TYPEINFO(WindowEx)

    void setupDynamicCapture(DynamicCapturePane* pane, u8 material_index);
    void Calculate(nn::ui2d::DrawInfo& draw_info, nn::ui2d::Pane::CalculateContext& context,
                   bool arg) override;
    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

private:
    DynamicCapturePane* mDynamicCapturePane;  // 0x138
    u8 mMaterialIndex;                        // 0x140
};

}  // namespace eui
