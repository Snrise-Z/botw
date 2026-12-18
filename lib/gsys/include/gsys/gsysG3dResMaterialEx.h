#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include <detail/aglUniformBlock.h>
#include <nn/gfx/gfx_Types.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderState.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResMaterial;
class ResShadingModel;
}  // namespace nn::g3d

namespace gsys {

class G3dResModelEx;
class IModelResourceCallback;
class MemBuffer;

/// A material extension that wraps a single material from a .bfres file.
class G3dResMaterialEx : public sead::hostio::Node {
public:
    G3dResMaterialEx();
    virtual ~G3dResMaterialEx();

    /// Returns the memory needed to hold a material built from `res_material`.
    static u64 calcRequiredMemorySize(const nn::g3d::ResMaterial* res_material);

    void initialize(G3dResModelEx* model, nn::g3d::ResMaterial* res_material, sead::Heap* heap1,
                    sead::Heap* heap2);
    void setResMaterial(nn::g3d::ResMaterial* res_material);
    void bindShader(const nn::g3d::ResShadingModel* shading_model, sead::Heap* heap1,
                    sead::Heap* heap2);
    void updateDependShader(G3dResModelEx* model, IModelResourceCallback* callback);
    /// Writes the averages of the shader statistics of the shapes drawn with the material to the
    /// material's uniform block.
    void updateResUBO(f32 stat0, f32 stat1, f32 stat2, f32 stat3);

    /// Stores the material object built from the wrapped material in `buffer` and returns its size.
    u64 setupMaterialObj(MemBuffer* buffer);
    /// Copies the material object into a graphics memory pool and returns its size.
    u64 setupMaterialObjBlock(nn::gfx::MemoryPool* memory_pool, u64 offset);

    /// The amount of memory the bound material object needs.
    u32 getMemorySize() const { return mMemorySize; }

    /// The material of the wrapped file.
    nn::g3d::ResMaterial* getResMaterial() const { return mResMaterial; }

    u32 getFlags() const { return mFlags; }
    void setFlags(u32 flags) { mFlags = flags; }

    /// The render state that was built from the material's render info.
    const ModelRenderState& getRenderState() const { return mRenderState; }

    /// Returns the value the material sets the shader option named `name` to, or null if the
    /// material does not set that option.
    const char* getShaderOption(const sead::SafeString& name) const;
    /// Returns whether the material sets the shader option named `name` to a non-zero value.
    bool isShaderOptionBool(const sead::SafeString& name) const;

private:
    friend class ModelDynamicEnvInfo;

    /// The shader parameter index of the material's point light colour.
    s16 mPointLightColorParamIndex;  // 0x08
    /// The shader parameter index of the first area environment data set.
    s16 mAreaEnvData0ParamIndex;  // 0x0a
    /// The shader parameter index of the second area environment data set.
    s16 mAreaEnvData1ParamIndex;  // 0x0c
    /// The shader parameter index of the material's cross-fade z-prepass alpha.
    s16 mXluZPrePassAlphaParamIndex;     // 0x0e
    nn::g3d::ResMaterial* mResMaterial;  // 0x10
    u8 _18[0xe0 - 0x18];                 // 0x18 (the shader of the material)
    /// The shader option bits of the material. They belong to the unmodelled shader member, but
    /// the render state sets them while it updates the material.
    u32 mFlags;            // 0xe0
    u8 _e4[0x298 - 0xe4];  // 0xe4
    /// The render state that was built from the material's render info.
    ModelRenderState mRenderState;  // 0x298
    /// The material object and the fields around it. The decompiled sead::GraphicsContext of
    /// mRenderState is four bytes longer than the original's, which moves the end of the render
    /// state to 0x328, so the unnamed region is eight bytes shorter here than in the original
    /// (where the material object sits at 0x320).
    u8 _328[0x3b8 - 0x328];  // 0x328
    /// The uniform block that holds the material's shader parameters.
    agl::UniformBlock mUniformBlock;  // 0x3b8
    /// The index of the area environment the material is drawn with, or -1 if it uses none.
    s8 mAreaEnvIndex;  // 0x430
    u8 _431[3];        // 0x431
    /// The amount of memory the bound material object needs.
    u32 mMemorySize;  // 0x434
    /// The size of the block buffer the material object is copied into.
    u32 mBlockBufferSize;  // 0x438
    u8 _43c[4];            // 0x43c
};
KSYS_CHECK_SIZE_NX150(G3dResMaterialEx, 0x440);

}  // namespace gsys
