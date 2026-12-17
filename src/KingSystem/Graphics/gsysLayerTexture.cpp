#include "KingSystem/Graphics/gsysLayerTexture.h"

#include <gfx/seadViewport.h>

#include <common/aglDrawContext.h>
#include <g3d/aglTextureUtilG3D.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglPrimitiveTexture.h>

namespace gsys {

LayerTexture::~LayerTexture() {
    freeDynamic_();
}

void LayerTexture::freeDynamic_() {
    if (!mDynamicTexture)
        return;

    agl::utl::DynamicTextureAllocator::instance()->free(mDynamicTexture);
    mDynamicTexture = nullptr;
    // Fall back to the one-pixel black 2D texture while no dynamic texture is allocated.
    mTextureData = agl::utl::PrimitiveTexture::instance()->getTextureSampler(2)->getTextureData();
}

void LayerTexture::allocDynamic_(const sead::Vector2f& physical_size,
                                 const sead::Vector2f& virtual_size, bool arg,
                                 agl::TextureFormat format) {
    freeDynamic_();

    mDynamicTexture = agl::utl::DynamicTextureAllocator::instance()->allocWithoutContext(
        nullptr, "layer texture", format, static_cast<u32>(physical_size.x),
        static_cast<u32>(physical_size.y), 1, nullptr,
        static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(~arg & 1), false, false);
    mTextureData = *mDynamicTexture;

    setUp_(physical_size, virtual_size);
}

// NON_MATCHING: the render buffer's physical area is clamped with floating-point min/max
// instructions instead of conditional selects on the value bits, the source texture address of the
// render target assignment is materialised before its destination, and the virtual size is copied
// with separate loads and stores instead of a pair; the calls, arguments and write order are
// identical.
void LayerTexture::setUp_(const sead::Vector2f& physical_size, const sead::Vector2f& virtual_size) {
    if (mTextureData.getTextureFormat() == agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm ||
        mTextureData.getTextureFormat() ==
            agl::TextureFormat::cTextureFormat_R10_G10_B10_A2_uNorm) {
        mRenderTargetColor.applyTextureData(mTextureData);
    }

    agl::g3d::TextureUtilG3D::convertToResTexture(&mResTextureData, mTextureData, nullptr);

    mRenderBuffer.setPhysicalArea(0.0f, 0.0f, physical_size.x, physical_size.y);
    mRenderBuffer.setVirtualSize(virtual_size);
}

void LayerTexture::bind_(agl::DrawContext* draw_context) {
    mRenderBuffer.bind(draw_context);

    sead::Viewport viewport(mRenderBuffer);
    viewport.apply(draw_context, mRenderBuffer);
}

}  // namespace gsys
