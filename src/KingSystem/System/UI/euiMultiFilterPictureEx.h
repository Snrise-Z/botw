#pragma once

#include "KingSystem/System/UI/euiDynamicCapturePane.h"
#include "KingSystem/System/UI/euiFrameBufferMultiFilter.h"
#include "KingSystem/System/UI/euiPictureEx.h"
#include "KingSystem/System/UI/ui2dBuildArgSet.h"

namespace eui {

/// A picture that runs a multi filter over a texture captured from itself before drawing.
class MultiFilterPictureEx : public PictureEx {
public:
    MultiFilterPictureEx(const nn::ui2d::ResPicture* res, const nn::ui2d::ResPicture* res2,
                         const nn::ui2d::BuildArgSet& args);
    MultiFilterPictureEx(const MultiFilterPictureEx& other, LayoutEx* layout);
    ~MultiFilterPictureEx() override;

    NN_RUNTIME_TYPEINFO(PictureEx)

    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

private:
    FrameBufferMultiFilter* mFrameBufferMultiFilter;  // 0x108
    nn::ui2d::TextureInfo mTextureInfo;               // 0x110
};
KSYS_CHECK_SIZE_NX150(MultiFilterPictureEx, 0x128);

}  // namespace eui
