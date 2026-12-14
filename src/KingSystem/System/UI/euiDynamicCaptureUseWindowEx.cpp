#include "KingSystem/System/UI/euiDynamicCaptureUseWindowEx.h"

namespace eui {

DynamicCaptureUseWindowEx::DynamicCaptureUseWindowEx(const nn::ui2d::ResWindow* res,
                                                     const nn::ui2d::ResWindow* res2,
                                                     const nn::ui2d::BuildArgSet& args)
    : WindowEx(res, res2, args), mDynamicCapturePane(nullptr), mMaterialIndex(0) {}

DynamicCaptureUseWindowEx::DynamicCaptureUseWindowEx(const DynamicCaptureUseWindowEx& other)
    : WindowEx(other), mDynamicCapturePane(other.mDynamicCapturePane),
      mMaterialIndex(other.mMaterialIndex) {}

DynamicCaptureUseWindowEx::~DynamicCaptureUseWindowEx() = default;

void DynamicCaptureUseWindowEx::setupDynamicCapture(DynamicCapturePane* pane, u8 material_index) {
    mDynamicCapturePane = pane;
    mMaterialIndex = material_index;
}

void DynamicCaptureUseWindowEx::DrawSelf(nn::ui2d::DrawInfo& draw_info,
                                         nn::gfx::CommandBuffer& command_buffer) {
    if (!mDynamicCapturePane || !mDynamicCapturePane->mTextureData)
        return;

    ApplyTextureInfoToMaterial(this, mDynamicCapturePane->mTextureInfo, mMaterialIndex);

    nn::ui2d::Window::DrawSelf(draw_info, command_buffer);
}

}  // namespace eui
