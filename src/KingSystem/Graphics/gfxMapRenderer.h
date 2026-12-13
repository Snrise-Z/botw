#pragma once

#include <common/aglRenderBuffer.h>
#include <driver/aglNVNtexture.h>
#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <gsys/gsysModelRenderContext.h>
#include <gsys/gsysModelRenderQueue.h>
#include <gsys/gsysModelRenderUnitNodeArray.h>
#include <hostio/seadHostIONode.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Renders the map (the map screen's terrain view).
class MapRenderer : public sead::hostio::Node {
public:
    MapRenderer();
    virtual ~MapRenderer();

private:
    /// One draw entry of a map draw object.
    struct DrawEntry {
        u32 _00;       // 0x00
        u32 _04;       // 0x04
        void* mData;   // 0x08
        u8 _10[0x58];  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(DrawEntry, 0x68);

    /// A map draw object tracked by the renderer.
    struct DrawObj {
        u32 mCount;           // 0x00
        u32 _04;              // 0x04
        DrawEntry* mEntries;  // 0x08
        u8 _10[0x10];         // 0x10
        u8 mIndex;            // 0x20
        u8 mFlags;            // 0x21
        u8 _22[0x06];         // 0x22
    };
    KSYS_CHECK_SIZE_NX150(DrawObj, 0x28);

    u32 _08;                                        // 0x08
    sead::CriticalSection mCS;                      // 0x10
    u64 _50;                                        // 0x50
    sead::DirectCamera mCamera0;                    // 0x58
    sead::DirectCamera mCamera1;                    // 0xc0
    sead::PerspectiveProjection mProjection;        // 0x128
    f32 _1e8;                                       // 0x1e8
    f32 _1ec;                                       // 0x1ec
    f32 _1f0;                                       // 0x1f0
    bool _1f4;                                      // 0x1f4
    void* _1f8;                                     // 0x1f8
    u32 _200;                                       // 0x200
    agl::utl::DebugTexturePage mDebugTexturePage;   // 0x208
    gsys::ModelRenderContext mModelRenderContext;   // 0x448
    gsys::ModelRenderUnitNodeArray mUnitNodeArray;  // 0x7d0
    gsys::ModelRenderQueue mRenderQueue;            // 0x7e8
    u32 _828;                                       // 0x828
    agl::RenderBuffer mRenderBuffer;                // 0x830
    sead::Viewport mViewport;                       // 0x898
    u64 _8b8;                                       // 0x8b8
    void* _8c0;                                     // 0x8c0
    agl::TextureSampler mTextureSampler0;           // 0x8c8

    // lib/agl stores the NVNtexture_ that agl::RenderTargetColor inherits from agl::TextureData in
    // untyped padding and treats the class as trivially destructible, so the texture is modelled
    // here directly.
    u8 _a38[0x58];                                       // 0xa38
    agl::driver::NVNtexture_ mRenderTargetColorTexture;  // 0xa90
    u8 _b58[0x58];                                       // 0xb58

    // Likewise for the NVNtexture_ that agl::RenderTargetDepth inherits from agl::TextureData.
    u8 _bb0[0x58];                                       // 0xbb0
    agl::driver::NVNtexture_ mRenderTargetDepthTexture;  // 0xc08
    u8 _cd0[0x58];                                       // 0xcd0

    // Likewise for the agl::TextureData's own NVNtexture_.
    u8 _d28[0x58];                                 // 0xd28
    agl::driver::NVNtexture_ mTextureDataTexture;  // 0xd80
    u8 _e48[0x08];                                 // 0xe48

    agl::TextureSampler mTextureSampler1;  // 0xe50
    void* _fc0;                            // 0xfc0
    void* _fc8;                            // 0xfc8
    u32 mDrawObjCount;                     // 0xfd0
    DrawObj** mDrawObjs;                   // 0xfd8
    u32 _fe0;                              // 0xfe0
    u32 _fe4;                              // 0xfe4
    u32 _fe8;                              // 0xfe8
    u32 _fec;                              // 0xfec
    void* _ff0;                            // 0xff0
    u32 _ff8;                              // 0xff8
    u32 _ffc;                              // 0xffc
    void* _1000;                           // 0x1000
    u16 _1008;                             // 0x1008
};
KSYS_CHECK_SIZE_NX150(MapRenderer, 0x1010);

}  // namespace ksys::gfx
