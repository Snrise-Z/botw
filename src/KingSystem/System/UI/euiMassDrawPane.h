#pragma once

#include <basis/seadTypes.h>
#include <common/aglTextureData.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include "KingSystem/System/UI/euiMassDrawMaterial.h"
#include "KingSystem/System/UI/euiPictureEx.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class ResPicture;
struct BuildArgSet;
}  // namespace nn::ui2d

namespace sead {
class Heap;
}

namespace eui {

/// A picture pane that stamps its texture as a mass of tiles, each with its own alpha, texture
/// coordinate and position offset.
class MassDrawPane : public PictureEx {
public:
    MassDrawPane(const nn::ui2d::ResPicture* res, const nn::ui2d::ResPicture* res2,
                 const nn::ui2d::BuildArgSet& args);
    MassDrawPane(const MassDrawPane& other);
    ~MassDrawPane() override;

    NN_RUNTIME_TYPEINFO(PictureEx)

    /// Allocates and clears the per-tile draw arrays.
    void initialize(sead::Heap* heap, s32 count);

    void Calculate(nn::ui2d::DrawInfo& draw_info, nn::ui2d::Pane::CalculateContext& context,
                   bool arg) override;
    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

private:
    agl::TextureData mTextureData;             // 0x108
    sead::Buffer<u8> mMassAlpha;               // 0x230
    sead::Buffer<u8> mMassTexIndex;            // 0x240
    sead::Buffer<sead::Vector2f> mMassOffset;  // 0x250
    bool mTextureReady;                        // 0x260
};
KSYS_CHECK_SIZE_NX150(MassDrawPane, 0x268);

}  // namespace eui
