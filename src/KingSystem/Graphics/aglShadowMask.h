#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gfx/seadColor.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglVertexAttribute.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "detail/aglUniformBlock.h"

namespace sead {
class Heap;
}

namespace agl::sdw {

/// Builds the shadow mask texture: a set of spheres and cylinders that are rasterized into an
/// offscreen buffer which is then used to mask out the shadows of the objects they cover.
class ShadowMask : public sead::hostio::Node {
public:
    /// One shadow-casting primitive. A type of 0 is a sphere, a type of 1 a cylinder; a non-zero
    /// height makes the object a cylinder.
    class Shape {
    public:
        s32 mType;                                     // 0x00
        sead::Vector3f mPosition;                      // 0x04
        f32 mRadius;                                   // 0x10
        f32 mHeight;                                   // 0x14
        sead::Color4f mColor{0.0f, 0.0f, 0.0f, 1.0f};  // 0x18
        f32 mScale;                                    // 0x28
    };
    static_assert(sizeof(Shape) == 0x2c);

    /// The per-cascade state of the mask: the uniform blocks the sphere and cylinder shaders read
    /// and the render targets the mask is drawn into.
    class Context {
    public:
        UniformBlock mScreenUniformBlock;                   // 0x00
        sead::Buffer<UniformBlock> mSphereUniformBlocks;    // 0x78
        sead::Buffer<UniformBlock> mCylinderUniformBlocks;  // 0x88
        TextureSampler mShadowTextureSampler;               // 0x98
        TextureSampler mMaskTextureSampler;                 // 0x208
        RenderTargetColor mRenderTargetColor;               // 0x378
        RenderBuffer mRenderBuffer;                         // 0x4f0
        TextureData* mTempTextureData;                      // 0x558
        RenderTargetDepth mRenderTargetDepth;               // 0x560
    };

    ShadowMask();
    virtual ~ShadowMask();

    void initialize(s32 cascade_num, s32 object_num_max, sead::Heap* heap);
    void calc();

    /// Flags selecting the shadow mask pass; bit 0 enables it and bits 1-2 select the variant.
    u32 getFlags() const { return mFlags; }

private:
    void calcGPUSphere(s32 index, const Context& context, const sead::Matrix34f& mtx34,
                       const sead::Matrix44f& mtx44) const;
    void calcGPUCylinder(s32 index, const Context& context, const sead::Matrix34f& mtx34,
                         const sead::Matrix44f& mtx44) const;

    s32 mObjectNumMax;                        // 0x08
    sead::Buffer<Context> mContexts;          // 0x10
    sead::Buffer<Shape> mObjects;             // 0x20
    VertexAttribute mQuadAttribute;           // 0x30
    VertexAttribute mSphereAttribute;         // 0x210
    VertexAttribute mCylinderAttribute;       // 0x3f0
    u32 mCalcFlags;                           // 0x5d0
    f32 mCalcStrength;                        // 0x5d4
    s32 mObjectNum;                           // 0x5d8
    utl::DebugTexturePage mDebugTexturePage;  // 0x5e0
    u32 mFlags;                               // 0x820
    f32 mStrength;                            // 0x824
    s32 mSourceNum;                           // 0x828
    sead::Buffer<Shape> mSourceObjects;       // 0x830
};
KSYS_CHECK_SIZE_NX150(ShadowMask, 0x840);
KSYS_CHECK_SIZE_NX150(ShadowMask::Context, 0x6d8);

}  // namespace agl::sdw
