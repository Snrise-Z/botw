#include "KingSystem/System/UI/euiMassDrawPane.h"

#include <common/aglDrawContext.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadProjection.h>
#include <math/seadMathCalcCommon.h>
#include <utility/aglDevTools.h>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/System/UI/euiDrawInfoEx.h"
#include "KingSystem/System/UI/euiNwAllocator.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace eui {

namespace {

/// Copies the used part of @a src into @a dst. Unlike sead::Buffer's assignment operator this
/// copies the elements; the missing part of dst is left as it is.
template <typename T>
void copyBuffer(sead::Buffer<T>& dst, const sead::Buffer<T>& src) {
    if (&dst == &src)
        return;

    const s32 count = sead::Mathi::min(dst.size(), src.size());
    T* dst_ptr = dst.getBufferPtr();
    const T* src_ptr = src.getBufferPtr();
    for (s32 i = 0; i < count; ++i)
        dst_ptr[i] = src_ptr[i];
}

}  // namespace

MassDrawPane::MassDrawPane(const nn::ui2d::ResPicture* res, const nn::ui2d::ResPicture* res2,
                           const nn::ui2d::BuildArgSet& args)
    : PictureEx(res, res2, args), mTextureData(), mMassAlpha(), mMassTexIndex(), mMassOffset(),
      mTextureReady(false) {}

// NON_MATCHING: the compiler canonicalises the element-copy loops with a forward index instead of
// a remaining count and materialises the minimum length as a value instead of selecting one of the
// buffers' sizes; the same bytes are copied.
MassDrawPane::MassDrawPane(const MassDrawPane& other)
    : PictureEx(other), mTextureData(), mMassAlpha(), mMassTexIndex(), mMassOffset(),
      mTextureReady(false) {
    if (other.mMassAlpha.getBufferPtr() != nullptr) {
        initialize(GetNwAllocatorHeap(), other.mMassAlpha.size());
        copyBuffer(mMassAlpha, other.mMassAlpha);
        copyBuffer(mMassTexIndex, other.mMassTexIndex);
        copyBuffer(mMassOffset, other.mMassOffset);
    }
}

MassDrawPane::~MassDrawPane() = default;

void MassDrawPane::initialize(sead::Heap* heap, s32 count) {
    mMassAlpha.tryAllocBuffer(count, heap);
    mMassAlpha.fill(0);
    mMassTexIndex.tryAllocBuffer(count, heap);
    mMassTexIndex.fill(0);
    mMassOffset.tryAllocBuffer(count, heap);
    mMassOffset.fill(sead::Vector2f::zero);
}

void MassDrawPane::Calculate(nn::ui2d::DrawInfo& draw_info,
                             nn::ui2d::Pane::CalculateContext& context, bool arg) {
    nn::ui2d::Pane::Calculate(draw_info, context, arg);
}

// NON_MATCHING: register allocation and instruction scheduling only; the per-tile temporaries are
// assigned to different registers and the projection-matrix query is scheduled around the
// tile-coordinate computation. The same texture, matrices, colours and draw_info.mProgramDirty
// store are emitted.
void MassDrawPane::DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) {
    const DrawInfoEx& draw_info_ex = static_cast<const DrawInfoEx&>(draw_info);
    const DrawInfoEx::RenderBufferInfo* info = draw_info_ex.mRenderBufferInfo;
    if (info == nullptr)
        return;
    if (mMassAlpha.getBufferPtr() == nullptr)
        return;

    if (!mTextureReady) {
        auto* material = reinterpret_cast<const MassDrawMaterial*>(GetMaterial());
        SetupAglTextureDataByTextureInfo(&mTextureData, *material->mTexMap->mTexture);
        mTextureReady = true;
    }

    info->mGraphicsContext->apply(info->mDrawContext);

    // agl keeps the texture fields protected, so view the texture data through an accessor.
    auto* texture = static_cast<agl::TextureDataAccessor*>(&mTextureData);
    const u32 tile_num_x = sead::Mathu::max(static_cast<u32>(texture->mSurface.mWidth), 1u);
    const u32 tile_num_y = sead::Mathi::max(texture->getMinHeight_(), texture->mSurface.mHeight);

    agl::TextureSampler sampler(mTextureData);

    const f32 width = GetSize().width;
    const f32 height = GetSize().height;
    const f32 m00 = mMtx.m[0][0];
    const f32 m03 = mMtx.m[0][3];
    const f32 m11 = mMtx.m[1][1];
    const f32 m13 = mMtx.m[1][3];

    sead::OrthoProjection projection(0.0f, 300.0f, *info->mViewport);

    const u8* material_color = reinterpret_cast<const MassDrawMaterial*>(GetMaterial())->mColor;
    sead::Color4f color(material_color[0] / 255.0f, material_color[1] / 255.0f,
                        material_color[2] / 255.0f, material_color[2] / 255.0f);

    const sead::Vector2f uv_scale(width / tile_num_x, height / tile_num_y);

    const f32 global_alpha = GetGlobalAlpha() / 255.0f;
    const f32 scale_x = m00 * width;
    const f32 scale_y = m11 * height;
    const f32 index_center = static_cast<f32>(tile_num_x / static_cast<u32>(width) - 1) * 0.5f;

    const u8* alpha = mMassAlpha.getBufferPtr();
    const u8* tex_index = mMassTexIndex.getBufferPtr();
    const sead::Vector2f* offset = mMassOffset.getBufferPtr();
    const s32 count = mMassAlpha.size();
    for (s32 i = 0; i < count; ++i) {
        if (alpha[i] == 0)
            continue;

        sead::Matrix34f tile_mtx;
        tile_mtx.m[0][0] = scale_x;
        tile_mtx.m[0][1] = 0.0f;
        tile_mtx.m[0][2] = 0.0f;
        tile_mtx.m[0][3] = m00 * offset[i].x + m03;
        tile_mtx.m[1][0] = 0.0f;
        tile_mtx.m[1][1] = scale_y;
        tile_mtx.m[1][2] = 0.0f;
        tile_mtx.m[1][3] = m11 * offset[i].y + m13;
        tile_mtx.m[2][0] = 0.0f;
        tile_mtx.m[2][1] = 0.0f;
        tile_mtx.m[2][2] = 0.0f;
        tile_mtx.m[2][3] = 0.0f;

        color.a = global_alpha * (alpha[i] / 255.0f);

        agl::utl::DevTools::drawTextureTexCoordMultColor(
            info->mDrawContext, sampler, tile_mtx, projection.getDeviceProjectionMatrix(), uv_scale,
            0.0f, sead::Vector2f(tex_index[i] - index_center, 0.0f), color);
    }

    draw_info.mProgramDirty = true;
}

}  // namespace eui
