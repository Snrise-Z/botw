#pragma once

#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <gfx/seadColor.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/util/util_IntrusiveList.h>
#include <prim/seadBitFlag.h>
#include <utility/aglMultiFilter.h>
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class TextureData;
}  // namespace agl

namespace eui {

class LayoutEx;

/// Applies the given texture info to a pane material.
void ApplyTextureInfoToMaterial(nn::ui2d::Pane* pane, const nn::ui2d::TextureInfo& info,
                                s32 material_index);

/// Fills the texture info with the given texture data. A null comp_sel keeps the default one.
bool SetupTextureInfoByAglTextureData(nn::ui2d::TextureInfo* info, const agl::TextureData& texture,
                                      const agl::TextureCompSel* comp_sel);

/// Initializes the given texture data from the texture that the given texture info describes.
bool SetupAglTextureDataByTextureInfo(agl::TextureData* texture_data,
                                      const nn::ui2d::TextureInfo& info);

/// A pane that captures a dynamic texture and can apply it to another pane's material.
class DynamicCapturePane : public nn::ui2d::Pane {
public:
    DynamicCapturePane(const nn::ui2d::ResPane* res, const nn::ui2d::BuildArgSet& args);
    DynamicCapturePane(const DynamicCapturePane& other, LayoutEx* layout);
    ~DynamicCapturePane() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    void Calculate(nn::ui2d::DrawInfo& draw_info, nn::ui2d::Pane::CalculateContext& context,
                   bool arg) override;
    void Draw(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

    /// Releases the texture produced by the last capture.
    void freeDynamicTexture();
    /// Scales the capture texture to the given size and applies it to the pane's material.
    void applyTextureInfoToMaterialForCalculate(nn::ui2d::Pane* pane, const nn::ui2d::Size& size,
                                                s32 material_index);

    /// Node in the list of dynamic capture panes that the current draw info has drawn.
    nn::util::IntrusiveListNode m_Link;  // 0xe0
    /// Capture state; uses the same bits as CapturePane's capture flags.
    sead::BitFlag<u8> mCaptureFlags;  // 0xf0
    u8 _f1[7];                        // 0xf1
    /// Clear color of the capture; null when the pane's user data does not request one.
    sead::Color4f* mClearColor;  // 0xf8
    /// Filter applied to the capture before it is used as a texture, if any.
    agl::utl::MultiFilter* mMultiFilter;  // 0x100
    /// Texture info describing the most recently captured texture.
    nn::ui2d::TextureInfo mTextureInfo;  // 0x108
    /// The most recently captured texture.
    agl::TextureData* mTextureData;  // 0x120
    /// Render buffer the panes are captured into.
    agl::RenderBuffer mRenderBuffer;  // 0x128
    /// Render target of the capture; the render buffer draws into it.
    agl::RenderTargetColor mRenderTargetColor;  // 0x190

private:
    void initialize_(LayoutEx* layout);
};
KSYS_CHECK_SIZE_NX150(DynamicCapturePane, 0x308);

}  // namespace eui
