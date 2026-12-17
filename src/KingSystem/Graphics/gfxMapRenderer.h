#pragma once

#include <common/aglRenderBuffer.h>
#include <driver/aglNVNtexture.h>
#include <gfx/seadCamera.h>
#include <gfx/seadColor.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <gsys/gsysModelRenderContext.h>
#include <gsys/gsysModelRenderQueue.h>
#include <gsys/gsysModelRenderUnitNodeArray.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class TextureData;
}

namespace gsys {
class ModelScene;
class ModelUnit;
}  // namespace gsys

namespace ksys::gfx {

/// Renders the map (the map screen's terrain view).
class MapRenderer : public sead::hostio::Node {
public:
    MapRenderer();
    virtual ~MapRenderer();

private:
    /// One model unit tracked by a draw entry.
    struct UnitEntry {
        s16 mUnitIndex;  // 0x00
        s8 mShift;       // 0x02
        u8 _03;          // 0x03 (padding before mValue)
        s32 mValue;      // 0x04
    };
    KSYS_CHECK_SIZE_NX150(UnitEntry, 0x08);

    /// One draw entry of a map draw object.
    struct DrawEntry {
        u32 mUnitNum;               // 0x00
        UnitEntry* mUnits;          // 0x08
        sead::SafeString mName;     // 0x10
        sead::Color4f mColor;       // 0x20
        sead::Vector3f mTranslate;  // 0x30
        sead::Vector3f mRotate;     // 0x3c
        sead::Vector3f mScale;      // 0x48
        sead::Vector2f mTexSrt;     // 0x54
        u16 mMaterialIndex;         // 0x5c
        u8 mMapLayerId;             // 0x5e
        u8 mFlags;                  // 0x5f
        u8 mPrevFlags;              // 0x60
        u8 mInitialized;            // 0x61
        u8 _62[0x68 - 0x62];        // 0x62 (padding)
    };
    KSYS_CHECK_SIZE_NX150(DrawEntry, 0x68);

    /// A map draw object tracked by the renderer.
    struct DrawObj {
        u32 mEntryNum;           // 0x00
        DrawEntry* mEntries;     // 0x08
        sead::SafeString mName;  // 0x10
        u8 mIndex;               // 0x20
        /// Bit 0 marks the objects whose draw entries have been allocated.
        u8 mFlags;            // 0x21
        u8 _22[0x28 - 0x22];  // 0x22 (padding)
    };
    KSYS_CHECK_SIZE_NX150(DrawObj, 0x28);

    /// A color or depth render target.
    ///
    /// lib/agl stores the NVNtexture_ that agl::RenderTargetColor/RenderTargetDepth inherit from
    /// agl::TextureData in untyped padding and treats the class as trivially destructible, so the
    /// texture is modelled here directly (as in gfxIdAnalyzerContext.h).
    struct RenderTarget {
        u8 _0[0x58];                        // 0x00
        agl::driver::NVNtexture_ mTexture;  // 0x58
        u8 _120[0x58];                      // 0x120
    };
    KSYS_CHECK_SIZE_NX150(RenderTarget, 0x178);

    /// A texture whose NVNtexture_ is stored in agl::TextureData's padding (see RenderTarget).
    struct Texture {
        u8 _0[0x58];                        // 0x00
        agl::driver::NVNtexture_ mTexture;  // 0x58
        u8 _120[0x08];                      // 0x120
    };
    KSYS_CHECK_SIZE_NX150(Texture, 0x128);

    /// The draw object slots that are in use, one array per frame buffer.
    struct DrawObjSlots {
        u32 mMax;   // 0x00
        u8* mUsed;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(DrawObjSlots, 0x10);

    // Selects how the map camera is set up when the renderer is updated.
    u32 mFlags;                 // 0x08
    sead::CriticalSection mCS;  // 0x10
    // Resolution of the map render target.
    u32 mWidth;                                     // 0x50
    u32 mHeight;                                    // 0x54
    sead::DirectCamera mCamera0;                    // 0x58
    sead::DirectCamera mCamera1;                    // 0xc0
    sead::PerspectiveProjection mProjection;        // 0x128
    f32 mFovy;                                      // 0x1e8
    f32 mNear;                                      // 0x1ec
    f32 mFar;                                       // 0x1f0
    u8 mShaderBufferIndex;                          // 0x1f4
    sead::Vector3f mTargetPos;                      // 0x1f8
    u8 _204[0x208 - 0x204];                         // 0x204 (padding)
    agl::utl::DebugTexturePage mDebugTexturePage;   // 0x208
    gsys::ModelRenderContext mModelRenderContext;   // 0x448
    gsys::ModelRenderUnitNodeArray mUnitNodeArray;  // 0x7d0
    gsys::ModelRenderQueue mRenderQueue;            // 0x7e8
    // Number of render unit nodes added to mUnitNodeArray for the current frame.
    u32 mRenderUnitNodeNum;                   // 0x828
    agl::RenderBuffer mRenderBuffer;          // 0x830
    sead::Viewport mViewport;                 // 0x898
    agl::TextureData* mColorTargetTexture;    // 0x8c0
    agl::TextureSampler mColorTargetSampler;  // 0x8c8

    RenderTarget mRenderTargetColor;  // 0xa38
    RenderTarget mRenderTargetDepth;  // 0xbb0
    Texture mLutTexture;              // 0xd28

    agl::TextureSampler mLutTextureSampler;  // 0xe50
    gsys::ModelScene* mModelScene;           // 0xfc0
    gsys::ModelUnit* mModelUnit;             // 0xfc8
    u32 mDrawObjCount;                       // 0xfd0
    DrawObj** mDrawObjs;                     // 0xfd8
    u32 mNextDrawObjIndex;                   // 0xfe0
    DrawObjSlots mDrawObjSlots[2];           // 0xfe8
    u8 mDrawObjBufferIndex;                  // 0x1008
    u8 mDefaultDrawObjIndex;                 // 0x1009
    u8 _100a[0x1010 - 0x100a];               // 0x100a (padding)
};
KSYS_CHECK_SIZE_NX150(MapRenderer, 0x1010);

}  // namespace ksys::gfx
