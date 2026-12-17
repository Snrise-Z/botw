#pragma once

#include <common/aglGPUMemBlock.h>
#include <common/aglRenderBuffer.h>
#include <container/seadBuffer.h>
#include <driver/aglNVNtexture.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class ShaderProgram;
}

namespace ksys::gfx {

/// Analyzes the depth buffer of the scene.
class DepthAnalyzer : public sead::hostio::Node {
public:
    DepthAnalyzer();
    virtual ~DepthAnalyzer();

    /// One analysis pass.
    struct Unit;

private:
    /// Behaviour flags. The constructor enables the analyzer and the half-resolution pass.
    enum Flag : u32 {
        Flag_Debug = 1 << 0,      ///< Draw the debug overlay.
        Flag_Enabled = 1 << 1,    ///< Run the analysis passes.
        Flag_HalfSize = 1 << 2,   ///< Halve the analysis resolution (used as a shift amount).
        Flag_UseCached = 1 << 3,  ///< Skip sampling and reuse the cached depth range.
    };
    u32 mFlags = Flag_Enabled | Flag_HalfSize;  // 0x08

    u32 _0c;  // 0x0c (not accessed by any known function)

    s32 mNumUnits = 0;                             // 0x10
    Unit* mUnits = nullptr;                        // 0x18
    agl::ShaderProgram* mShaderProgram = nullptr;  // 0x20
    agl::utl::DebugTexturePage mDebugTexturePage;  // 0x28

    /// The size of the analysis textures and of the depth grid.
    s32 mWidth = 3;   // 0x268
    s32 mHeight = 3;  // 0x26c

    sead::Buffer<f32> mBuffer;  // 0x270
    s32 mBufferIndex = 0;       // 0x280

    u8 _284 = 1;  // 0x284 (written by the constructor; offsets a shader program index)

    // Tuning parameters for the depth analysis.
    f32 mFovChangeRate = 4.0f;     // 0x288
    f32 mMoveChangeRate = 1.5f;    // 0x28c
    f32 _290 = 1.5f;               // 0x290 (written by the constructor but never read)
    f32 mAngleChangeRate = 0.15f;  // 0x294
    f32 mDistanceBias = 1.0f;      // 0x298
    f32 mNearBias = 0.001f;        // 0x29c
    f32 _2a0 = 0.4f;               // 0x2a0 (written by the constructor but never read)
    f32 mAlphaScale = 1.0f;        // 0x2a4
    f32 mAlphaLimit = 200.0f;      // 0x2a8
    f32 mAlphaRate = 1.5f;         // 0x2ac
    f32 mAlphaThreshold = 0.7f;    // 0x2b0
};
KSYS_CHECK_SIZE_NX150(DepthAnalyzer, 0x2b8);

/// A set of textures that is shared by one analysis pass.
struct DepthAnalyzer::Unit {
    /// A texture and the memory block that backs it.
    struct Texture {
        u8 _0[0x58];                        // 0x000 (leading fields of the agl::TextureData)
        agl::driver::NVNtexture_ mTexture;  // 0x058
        const char* mDebugLabel;            // 0x120
        agl::GPUMemBlock<u8> mMemBlock;     // 0x128
    };
    KSYS_CHECK_SIZE_NX150(Texture, 0x160);

    /// A colour render target. Its texture is modelled directly because lib/agl stores the
    /// agl::TextureData NVNtexture_ in untyped padding and treats the class as trivially
    /// destructible.
    struct ColorTarget {
        u8 _0[0x58];                        // 0x000 (leading fields of the agl::TextureData)
        agl::driver::NVNtexture_ mTexture;  // 0x058
        const char* mDebugLabel;            // 0x120
        u8 _128[0x50];                      // 0x128 (agl::RenderTargetColor's private state)
    };
    KSYS_CHECK_SIZE_NX150(ColorTarget, 0x178);

    /// One cell of the depth analysis grid: the minimum and maximum depth sampled for the cell
    /// and its per-cell depth/weight values.
    struct Record {
        sead::Vector3f mMin;  // 0x00
        sead::Vector3f mMax;  // 0x0c
        f32 mDepth;           // 0x18
        f32 mWeight;          // 0x1c
    };
    KSYS_CHECK_SIZE_NX150(Record, 0x20);

    /// The textures and view/projection state for one analysis pass.
    struct TextureSet {
        /// The view/projection state for one analysis pass. init() seeds mNear, mFar and mFovY
        /// with 0.1, 1000 and 50 degrees (the FOV is in degrees); the values are later copied
        /// from the unit's view frustum.
        struct Context {
            sead::Matrix34f mViewMatrix;         // 0x00
            sead::Matrix34f mInverseViewMatrix;  // 0x30
            f32 mNear;                           // 0x60
            f32 mFar;                            // 0x64
            f32 mFovY;                           // 0x68
            u8 mFlags;                           // 0x6c
        };
        KSYS_CHECK_SIZE_NX150(Context, 0x70);

        Texture mTextures0[4];  // 0x000
        Context mContext0;      // 0x580
        Texture mTextures1[4];  // 0x5f0
        Context mContext1;      // 0xb70

        ~TextureSet();
    };
    KSYS_CHECK_SIZE_NX150(TextureSet, 0xbe0);

    agl::UniformBlock mUniformBlock;  // 0x000
    agl::RenderBuffer mRenderBuffer;  // 0x078
    ColorTarget mColor0;              // 0x0e0
    ColorTarget mColor1;              // 0x258
    agl::TextureSampler mSampler0;    // 0x3d0
    agl::TextureSampler mSampler1;    // 0x540
    TextureSet mTextureSet;           // 0x6b0

    /// The bounds of the depth samples gathered from the texture set.
    sead::Vector3f mBoundsMin;  // 0x1290
    sead::Vector3f mBoundsMax;  // 0x129c

    sead::Buffer<Record> mBuffer;  // 0x12a8

    agl::cull::ViewFrustumCulling mViewFrustumCulling;  // 0x12b8

    /// The depth analysis results.
    f32 mMaxDistance;  // 0x14f0
    f32 mAvgDepth;     // 0x14f4
    f32 mAvgWeight;    // 0x14f8
    f32 mFocusDepth;   // 0x14fc

    /// Per-unit pass flags. The debug overlay reports the warp (0x4), touch (0x10) and clip
    /// (0x40) passes from these bits.
    enum UnitFlag : u8 {
        UnitFlag_Warp = 1 << 2,
        UnitFlag_Touch = 1 << 4,
        UnitFlag_Clip = 1 << 6,
    };
    u8 mFlags;                 // 0x1500
    u8 mTextureSetIndex;       // 0x1501
    u8 _1502[2];               // 0x1502 (padding)
    sead::Vector3f mPosition;  // 0x1504
    sead::Vector3f mTarget;    // 0x1510
    f32 mFovY;                 // 0x151c
    f32 mRenderNear;           // 0x1520
    f32 mRenderFar;            // 0x1524
    f32 mLodRatio;             // 0x1528
    u32 mState;                // 0x152c (updated atomically)
};
KSYS_CHECK_SIZE_NX150(DepthAnalyzer::Unit, 0x1530);

}  // namespace ksys::gfx
