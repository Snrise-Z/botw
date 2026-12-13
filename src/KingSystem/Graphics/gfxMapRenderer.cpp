#include "KingSystem/Graphics/gfxMapRenderer.h"

namespace ksys::gfx {

// NON_MATCHING: the render target and texture members are modelled with their NVNtexture_
// directly, so the constructor calls NVNtexture_() instead of the agl::RenderTarget*/
// agl::TextureData constructors; in addition the trailing pointer/counter members are cleared in a
// different order (instruction scheduling).
MapRenderer::MapRenderer()
    : _08(0), mCS(), _50(0x28000000280), mCamera0(), mCamera1(), mProjection(), _1e8(45.0f),
      _1ec(10.0f), _1f0(1500.0f), _1f4(false), _1f8(nullptr), _200(0), mDebugTexturePage(),
      mModelRenderContext(), mUnitNodeArray(), mRenderQueue(), _828(0), mRenderBuffer(),
      mViewport(), _8c0(nullptr), mTextureSampler0(), mRenderTargetColorTexture(),
      mRenderTargetDepthTexture(), mTextureDataTexture(), mTextureSampler1(), _fc0(nullptr),
      _fc8(nullptr), mDrawObjCount(0), mDrawObjs(nullptr), _fe0(0), _fe8(0), _ff0(nullptr), _ff8(0),
      _1000(nullptr), _1008(0) {}

// NON_MATCHING: the render target and texture members are modelled with their NVNtexture_
// directly, so their destructors are the NVNtexture_ ones rather than the out-of-line
// agl::RenderTarget*/agl::TextureData ones that the original calls; the same GPU textures are
// released. The draw object cleanup loop is also laid out differently.
MapRenderer::~MapRenderer() {
    for (s32 i = 0; i != 0x40; ++i) {
        DrawObj* obj = static_cast<u32>(i) < mDrawObjCount ? mDrawObjs[i] : mDrawObjs[0];
        if (obj == nullptr || (obj->mFlags & 1) == 0)
            continue;

        DrawEntry* entry = obj->mEntries;
        for (u32 n = obj->mCount; n != 0; --n, ++entry) {
            if (entry->mData != nullptr) {
                operator delete[](entry->mData);
                entry->mData = nullptr;
                entry->_00 = 0;
            }
        }

        if (obj->mEntries != nullptr) {
            operator delete[](static_cast<void*>(reinterpret_cast<u8*>(obj->mEntries) - 8));
            obj->mEntries = nullptr;
            obj->mCount = 0;
        }

        const u8 index = obj->mIndex;
        operator delete(obj);
        if (index < mDrawObjCount)
            mDrawObjs[index] = nullptr;
        else
            mDrawObjs[0] = nullptr;
    }

    if (mDrawObjs != nullptr) {
        operator delete[](mDrawObjs);
        mDrawObjs = nullptr;
        mDrawObjCount = 0;
    }
}

}  // namespace ksys::gfx
