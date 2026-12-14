#pragma once

#include <nn/ui2d/ui2d_Pane.h>
#include <nn/util/util_IntrusiveList.h>
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class TextureData;

/// The component selection of a texture; not declared by the (not yet decompiled) agl headers.
enum class TextureCompSel;
}  // namespace agl

namespace eui {

class LayoutEx;

/// Applies the given texture info to a pane material.
void ApplyTextureInfoToMaterial(nn::ui2d::Pane* pane, const nn::ui2d::TextureInfo& info,
                                s32 material_index);

/// Fills the texture info with the given texture data. A null comp_sel keeps the default one.
void SetupTextureInfoByAglTextureData(nn::ui2d::TextureInfo* info, const agl::TextureData& texture,
                                      const agl::TextureCompSel* comp_sel);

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

    void freeDynamicTexture();
    void applyTextureInfoToMaterialForCalculate(nn::ui2d::Pane* pane, const nn::ui2d::Size& size,
                                                s32 material_index);

    nn::util::IntrusiveListNode m_Link;  // 0xe0
    u8 _f0;                              // 0xf0
    u8 _f1[7];                           // 0xf1
    u8 _f8[8];                           // 0xf8
    u8 _100[8];                          // 0x100
    nn::ui2d::TextureInfo mTextureInfo;  // 0x108
    agl::TextureData* mTextureData;      // 0x120
};

}  // namespace eui
