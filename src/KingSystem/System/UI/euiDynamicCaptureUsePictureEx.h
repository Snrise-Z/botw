#pragma once

#include "KingSystem/System/UI/euiDynamicCapturePane.h"
#include "KingSystem/System/UI/euiPictureEx.h"

namespace eui {

/// A picture that applies a dynamically captured texture to one of its materials.
class DynamicCaptureUsePictureEx : public PictureEx {
public:
    DynamicCaptureUsePictureEx(const nn::ui2d::ResPicture* res, const nn::ui2d::ResPicture* res2,
                               const nn::ui2d::BuildArgSet& args);
    DynamicCaptureUsePictureEx(const DynamicCaptureUsePictureEx& other);
    ~DynamicCaptureUsePictureEx() override;

    NN_RUNTIME_TYPEINFO(PictureEx)

    void setupDynamicCapture(DynamicCapturePane* pane, u8 material_index);
    void Calculate(nn::ui2d::DrawInfo& draw_info, nn::ui2d::Pane::CalculateContext& context,
                   bool arg) override;
    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

private:
    DynamicCapturePane* mDynamicCapturePane;  // 0x108
    u8 mMaterialIndex;                        // 0x110
};

}  // namespace eui
