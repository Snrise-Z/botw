#include "KingSystem/System/UI/euiDynamicCaptureUseWindowEx.h"

#include <nn/ui2d/ui2d_LayoutSizeView.h>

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

void DynamicCaptureUseWindowEx::Calculate(nn::ui2d::DrawInfo& draw_info,
                                          nn::ui2d::Pane::CalculateContext& context, bool arg) {
    if (mDynamicCapturePane != nullptr) {
        // The capture texture is scaled to the size of the layout it is calculated in. The layout
        // keeps that size private, and the view of it names the two floats it is made of.
        const auto* layout = reinterpret_cast<const nn::ui2d::LayoutSizeView*>(context.mLayout);
        const nn::ui2d::Size& size = reinterpret_cast<const nn::ui2d::Size&>(layout->mWidth);
        mDynamicCapturePane->applyTextureInfoToMaterialForCalculate(this, size, mMaterialIndex);
    }

    nn::ui2d::Window::Calculate(draw_info, context, arg);
}

void DynamicCaptureUseWindowEx::DrawSelf(nn::ui2d::DrawInfo& draw_info,
                                         nn::gfx::CommandBuffer& command_buffer) {
    if (!mDynamicCapturePane || !mDynamicCapturePane->mTextureData)
        return;

    ApplyTextureInfoToMaterial(this, mDynamicCapturePane->mTextureInfo, mMaterialIndex);

    nn::ui2d::Window::DrawSelf(draw_info, command_buffer);
}

}  // namespace eui
