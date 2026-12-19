#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <prim/seadDelegate.h>

#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace agl {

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

    void initialize(int a, int b, sead::Heap* heap);
    void clear(int a, int b);
    void setSceneMaterial(const ModelNW* model);
    void setEnvStruct(int index, void* data, unsigned long size);
    void setAreaOverride(int index, float value, int a, int b);
    agl::UniformBlock* getContextRenderUBO(int index) const;

    /// Declares and creates the context uniform block that \a block holds.
    static void createContextUBO(agl::UniformBlock* block, sead::Heap* heap);
    /// Declares and creates the environment uniform block that \a block holds.
    static void createEnvUBO(agl::UniformBlock* block, sead::Heap* heap);

    /// Returns the environment uniform block of the given view, declared by createEnvUBO and filled
    /// with the environment data of \a mgr. Passing -1 returns the shared environment block.
    agl::UniformBlock* getEnvUBO(const agl::env::EnvObjSetMgr* mgr, int index) const;

    void calcGpuViewFlush(int view_index, const sead::Matrix34f& view_matrix,
                          const sead::Matrix44f& proj_matrix,
                          const agl::cull::ViewFrustumCulling& culling, bool a, bool b);

    /// Uploads the state the visualize shader draws with: the visualize mask split in two words,
    /// the mask of visualize types, a value, the bounds of the visualized range and the matrix.
    void calcGpuVisualize(u32 mask_low, u32 mask_high, u32 type_mask, u32 value, u32 min,
                          u32 center, u32 max, const sead::Matrix34f& matrix);

private:
    /// One environment uniform block. It is an agl::UniformBlock plus the per-area override, the
    /// callback that fills the environment struct and the flag that marks the block as filled.
    class EnvUBO : public agl::UniformBlock {
    public:
        s16 mAreaOverrideIndex0;                           // 0x78
        s16 mAreaOverrideIndex1;                           // 0x7a
        f32 mAreaOverrideBlend;                            // 0x7c
        void* mEnvStruct;                                  // 0x80
        u32 mEnvStructSize;                                // 0x88
        sead::AnyDelegate1<const CallbackArg&> mCallback;  // 0x90
        u8 mFlags;                                         // 0xb0
    };
    KSYS_CHECK_SIZE_NX150(EnvUBO, 0xb8);

    /// One context uniform block: a flag byte followed by the uniform block.
    class ContextUBO {
    public:
        u8 mFlags;  // 0x00

    private:
        u8 _01[7];  // 0x01

    public:
        agl::UniformBlock mBlock;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(ContextUBO, 0x80);

    /// Blends the two fog objects into the five fog uniforms that start at \a index.
    static void setFogUBO(agl::env::Fog* fog0, agl::env::Fog* fog1, agl::UniformBlock* ubo,
                          int index, f32 blend, f32 fallback);

    mutable sead::Buffer<ContextUBO> mContextUBOs;  // 0x00
    u8 _10[0x28];                                   // 0x10
    mutable sead::Buffer<EnvUBO> mEnvUBOs;          // 0x38
    u8 mAreaIndex;                                  // 0x48
    u8 _49[7];                                      // 0x49
    const ModelNW* mSceneMaterial;                  // 0x50
};
KSYS_CHECK_SIZE_NX150(ShaderContext, 0x58);

}  // namespace gsys
