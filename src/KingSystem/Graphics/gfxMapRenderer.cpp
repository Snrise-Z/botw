#include "KingSystem/Graphics/gfxMapRenderer.h"

namespace ksys::gfx {

// NON_MATCHING: the render target and texture members are modelled with their NVNtexture_
// directly, so the constructor calls NVNtexture_() instead of the agl::RenderTarget*/
// agl::TextureData constructors; in addition the trailing pointer/counter members are cleared in a
// different order (instruction scheduling).
MapRenderer::MapRenderer()
    : mFlags(0), mCS(), mWidth(0x280), mHeight(0x280), mCamera0(), mCamera1(), mProjection(),
      mFovy(45.0f), mNear(10.0f), mFar(1500.0f), mShaderBufferIndex(0),
      mTargetPos(0.0f, 0.0f, 0.0f), mDebugTexturePage(), mModelRenderContext(), mUnitNodeArray(),
      mRenderQueue(), mRenderUnitNodeNum(0), mRenderBuffer(), mViewport(),
      mColorTargetTexture(nullptr), mColorTargetSampler(), mLutTextureSampler(),
      mModelScene(nullptr), mModelUnit(nullptr), mDrawObjCount(0), mDrawObjs(nullptr),
      mNextDrawObjIndex(0), mDrawObjSlots{{0, nullptr}, {0, nullptr}}, mDrawObjBufferIndex(0),
      mDefaultDrawObjIndex(0) {}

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
        for (u32 n = obj->mEntryNum; n != 0; --n, ++entry) {
            if (entry->mUnits != nullptr) {
                operator delete[](entry->mUnits);
                entry->mUnits = nullptr;
                entry->mUnitNum = 0;
            }
        }

        if (obj->mEntries != nullptr) {
            operator delete[](static_cast<void*>(reinterpret_cast<u8*>(obj->mEntries) - 8));
            obj->mEntries = nullptr;
            obj->mEntryNum = 0;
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
