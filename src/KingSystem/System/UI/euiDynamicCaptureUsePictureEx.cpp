#include "KingSystem/System/UI/euiDynamicCaptureUsePictureEx.h"

#include <nn/ui2d/ui2d_LayoutSizeView.h>

namespace eui {

DynamicCaptureUsePictureEx::DynamicCaptureUsePictureEx(const nn::ui2d::ResPicture* res,
                                                       const nn::ui2d::ResPicture* res2,
                                                       const nn::ui2d::BuildArgSet& args)
    : PictureEx(res, res2, args), mDynamicCapturePane(nullptr), mMaterialIndex(0) {}

DynamicCaptureUsePictureEx::DynamicCaptureUsePictureEx(const DynamicCaptureUsePictureEx& other)
    : PictureEx(other), mDynamicCapturePane(other.mDynamicCapturePane),
      mMaterialIndex(other.mMaterialIndex) {}

DynamicCaptureUsePictureEx::~DynamicCaptureUsePictureEx() = default;

void DynamicCaptureUsePictureEx::setupDynamicCapture(DynamicCapturePane* pane, u8 material_index) {
    mDynamicCapturePane = pane;
    mMaterialIndex = material_index;
}

void DynamicCaptureUsePictureEx::Calculate(nn::ui2d::DrawInfo& draw_info,
                                           nn::ui2d::Pane::CalculateContext& context, bool arg) {
    if (mDynamicCapturePane != nullptr) {
        const auto* layout = reinterpret_cast<const nn::ui2d::LayoutSizeView*>(context.mLayout);
        mDynamicCapturePane->applyTextureInfoToMaterialForCalculate(this, layout->mSize,
                                                                    mMaterialIndex);
    }

    nn::ui2d::Picture::Calculate(draw_info, context, arg);
}

void DynamicCaptureUsePictureEx::DrawSelf(nn::ui2d::DrawInfo& draw_info,
                                          nn::gfx::CommandBuffer& command_buffer) {
    if (!mDynamicCapturePane || !mDynamicCapturePane->mTextureData)
        return;

    ApplyTextureInfoToMaterial(this, mDynamicCapturePane->mTextureInfo, mMaterialIndex);

    nn::ui2d::Picture::DrawSelf(draw_info, command_buffer);
}

}  // namespace eui
