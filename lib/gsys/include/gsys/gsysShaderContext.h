#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>

#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
class Viewport;
}  // namespace sead

namespace agl {

class DrawContext;
class RenderBuffer;
class ShaderLocation;

namespace cull {
class ViewFrustumCulling;
}

namespace env {
class EnvObjSetMgr;
class Fog;
}  // namespace env
}  // namespace agl

namespace gsys {

class ModelNW;
class ModelSceneGI;

/// Holds the shader-side state (uniform blocks, context buffers) used while a model is drawn.
class ShaderContext {
public:
    /// The argument a shader context callback is invoked with. It identifies the environment UBO
    /// being built, its area and the environment object set the data is read from.
    struct CallbackArg {
        s32 mArea;                                    // 0x00
        s32 mIndex;                                   // 0x04
        void* mEnvStruct;                             // 0x08
        const agl::env::EnvObjSetMgr* mEnvObjSetMgr;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(CallbackArg, 0x18);

    ShaderContext();
    ~ShaderContext();

    void initialize(int num_contexts, int num_views, sead::Heap* heap);
    /// Resets the context uniform block of every view and the environment uniform blocks to their
    /// cleared state; \a area is the context that is drawn and \a view the view it is drawn for.
    void clear(int area, int view);
    void setSceneMaterial(const ModelNW* model);
    void setEnvStruct(int index, void* data, unsigned long size);
    void setAreaOverride(int index, float blend, int index0, int index1);
    agl::UniformBlock* getContextRenderUBO(int index) const;

    /// Declares and creates the context uniform block that \a block holds.
    static void createContextUBO(agl::UniformBlock* block, sead::Heap* heap);
    /// Declares and creates the environment uniform block that \a block holds.
    static void createEnvUBO(agl::UniformBlock* block, sead::Heap* heap);

    /// Returns the environment uniform block of the given view, declared by createEnvUBO and filled
    /// with the environment data of \a mgr. Passing -1 returns the shared environment block.
    agl::UniformBlock* getEnvUBO(const agl::env::EnvObjSetMgr* mgr, int index) const;

    void calcGpuRenderBuffer(const agl::RenderBuffer& render_buffer,
                             const sead::Viewport& viewport);
    /// Uploads the far distance of each of the four depth shadow cascades and the texel size of the
    /// depth shadow map.
    void calcGpuDepthShadow(f32 cascade0_far, f32 cascade1_far, f32 cascade2_far, f32 cascade3_far,
                            const sead::Vector2f& texel_size);
    void calcGpuDepthShadowCascade(int cascade_index, const sead::Matrix44f& matrix);
    void calcGpuStaticDepthShadow(const sead::Matrix44f& matrix);
    void calcGpuMaskDepthShadow(int index, const sead::Matrix44f& matrix);
    void calcGpuProjectionShadow(const sead::Matrix34f& matrix0, f32 density0,
                                 const sead::Matrix34f& matrix1, f32 density1);
    void calcGpuLight();
    void calcGpuViewFlush(int view_index, const sead::Matrix34f& view_matrix,
                          const sead::Matrix44f& proj_matrix,
                          const agl::cull::ViewFrustumCulling& culling, bool force,
                          bool static_view);
    /// Uploads the values of the scene's four frame timers.
    void calcGpuShaderFrame(f32 timer0, f32 timer1, f32 timer2, f32 timer3);

    /// Uploads the state the visualize shader draws with: the visualize mask split in two words,
    /// the mask of visualize types, a value, the bounds of the visualized range and the matrix.
    void calcGpuVisualize(u32 mask_low, u32 mask_high, u32 type_mask, u32 value, u32 min,
                          u32 center, u32 max, const sead::Matrix34f& matrix);

    /// Uploads the dynamic data buffer of the scene material.
    void loadSceneMaterial(agl::DrawContext* draw_context,
                           const agl::ShaderLocation& location) const;

private:
    /// Fills in the light parameters before uploading them with calcGpuLight.
    friend class ModelSceneGI;

    /// One environment uniform block. It is an agl::UniformBlock plus the per-area override, the
    /// callback that fills the environment struct and the flag that marks the block as filled.
    struct EnvUBO {
        agl::UniformBlock mBlock;                          // 0x00
        s16 mAreaOverrideIndex0;                           // 0x78
        s16 mAreaOverrideIndex1;                           // 0x7a
        f32 mAreaOverrideBlend;                            // 0x7c
        void* mEnvStruct;                                  // 0x80
        u32 mEnvStructSize;                                // 0x88
        sead::AnyDelegate1<const CallbackArg&> mCallback;  // 0x90
        u8 mFlags = 0;                                     // 0xb0
    };
    KSYS_CHECK_SIZE_NX150(EnvUBO, 0xb8);

    /// One context uniform block: a flag byte followed by the uniform block.
    class ContextUBO {
    public:
        /// Bit 0 is set once the block has been requested for drawing with getContextRenderUBO.
        u8 mFlags = 0;  // 0x00

    private:
        u8 _01[7];  // 0x01

    public:
        agl::UniformBlock mBlock;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(ContextUBO, 0x80);

    /// Restores the context uniform block of one view to its initial values.
    static void initializeContextUBO(agl::UniformBlock* block);
    /// Blends the two fog objects into the five fog uniforms that start at \a index.
    static void setFogUBO(agl::env::Fog* fog0, agl::env::Fog* fog1, agl::UniformBlock* ubo,
                          int index, f32 blend, f32 fallback);

    mutable sead::Buffer<ContextUBO> mContextUBOs;  // 0x00
    /// The two scene light parameters that are uploaded as the first two components of the light
    /// parameter vector of the context block; the remaining two are fixed to 1.0.
    sead::Vector2f mSceneLightParams;  // 0x10
    /// The normalised direction of the primary light of the scene and its intensity.
    sead::Vector3f mPrimaryLightDir;  // 0x18
    f32 mPrimaryLightIntensity;       // 0x24
    /// The normalised direction of the light of view 2 and its intensity.
    sead::Vector3f mSecondaryLightDir;      // 0x28
    f32 mSecondaryLightIntensity;           // 0x34
    mutable sead::Buffer<EnvUBO> mEnvUBOs;  // 0x38
    u8 mAreaIndex;                          // 0x48
    u8 _49[7];                              // 0x49
    const ModelNW* mSceneMaterial;          // 0x50
};
KSYS_CHECK_SIZE_NX150(ShaderContext, 0x58);

}  // namespace gsys
