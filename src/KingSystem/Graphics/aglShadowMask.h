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

namespace gsys {
class ModelSceneShadow;
}

namespace agl {
class DrawContext;
class ShaderProgram;

namespace utl {
class PrimitiveShape;
}  // namespace utl
}  // namespace agl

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
    /// and the render targets the mask is drawn into. The graphics resources are mutable so that
    /// the const draw functions can update their GPU state.
    class Context {
    public:
        UniformBlock mScreenUniformBlock;                   // 0x00
        sead::Buffer<UniformBlock> mSphereUniformBlocks;    // 0x78
        sead::Buffer<UniformBlock> mCylinderUniformBlocks;  // 0x88
        mutable TextureSampler mShadowTextureSampler;       // 0x98
        mutable TextureSampler mMaskTextureSampler;         // 0x208
        mutable RenderTargetColor mRenderTargetColor;       // 0x378
        mutable RenderBuffer mRenderBuffer;                 // 0x4f0
        mutable TextureData* mTempTextureData;              // 0x558
        mutable RenderTargetDepth mRenderTargetDepth;       // 0x560
    };

    ShadowMask();
    virtual ~ShadowMask();

    void initialize(s32 cascade_num, s32 object_num_max, sead::Heap* heap);
    void calc();

    /// Draws the mask of the given cascade. The mask is rasterized into the render buffer and the
    /// temporary texture is the sampler the caller provides for the scene render target.
    void draw(DrawContext* draw_context, s32 context_index, const RenderBuffer& render_buffer,
              const RenderTargetDepth& render_target_depth, const TextureData& texture_data) const;

    /// Flags selecting the shadow mask pass; bit 0 enables it and bits 1-2 select the variant.
    u32 getFlags() const { return mFlags; }

    /// Bits of mCalcFlags.
    enum CalcFlag : u32 {
        /// The mask is calculated and drawn.
        CalcFlag_Enable = 1 << 0,
        /// Depth testing is disabled while the mask is drawn.
        CalcFlag_DisableDepthTest = 1 << 1,
    };

private:
    friend class gsys::ModelSceneShadow;

    void calcGPU(s32 context_index, const sead::Matrix34f& mtx34, const sead::Matrix44f& mtx44,
                 f32 near, f32 far, f32 tan_half_fovy, f32 aspect, s32 width, s32 height) const;
    void calcGPUSphere(s32 index, const Context& context, const sead::Matrix34f& mtx34,
                       const sead::Matrix44f& mtx44) const;
    void calcGPUCylinder(s32 index, const Context& context, const sead::Matrix34f& mtx34,
                         const sead::Matrix44f& mtx44) const;
    void drawPrimSphere(DrawContext* draw_context, s32 object_index, const Context& context,
                        const utl::PrimitiveShape* shape, const ShaderProgram* shader) const;
    void drawPrimCylinder(DrawContext* draw_context, s32 object_index, const Context& context,
                          const utl::PrimitiveShape* shape, const ShaderProgram* shader) const;
    void drawFullScrQuad(DrawContext* draw_context, const Context& context) const;
    void setupOffscrBuffer(DrawContext* draw_context, const RenderBuffer& render_buffer,
                           const RenderTargetDepth& render_target_depth,
                           const Context& context) const;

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
