#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <stddef.h>

#include <common/aglGPUMemAddr.h>
#include <detail/aglUniformBlock.h>
#include <nn/g3d/MaterialObj.h>
#include <nn/gfx/gfx_Types.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderState.h"
#include "gsys/gsysModelShader.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResMaterial;
class ResShadingModel;
class ResShaderProgram;
}  // namespace nn::g3d

namespace gsys {

class G3dResModelEx;
class G3dResShapeEx;
class G3dResShaderProgramEx;
class IModelResourceCallback;
class MemBuffer;
class ModelShaderVariationKey;

/// A material extension that wraps a single material from a .bfres file.
class G3dResMaterialEx : public sead::hostio::Node {
public:
    G3dResMaterialEx();
    virtual ~G3dResMaterialEx();

    /// Returns the memory needed to hold a material built from `res_material`.
    static u64 calcRequiredMemorySize(const nn::g3d::ResMaterial* res_material);

    /// The dependent shader parameters of the material, in the order the parameter indices are
    /// stored in.
    enum ParamIndex {
        /// The point light colour.
        ParamIndex_PointLightColor,
        /// The first area environment data set.
        ParamIndex_AreaEnvData0,
        /// The second area environment data set.
        ParamIndex_AreaEnvData1,
        /// The cross-fade z-prepass alpha.
        ParamIndex_XluZPrePassAlpha,
        ParamIndex_Num,
    };

    /// The result of a shader program search for a material.
    struct ShaderSearchResult {
        /// The shader of the material that was searched.
        ModelShader* mShader;  // 0x00
        /// The shading model the shader program belongs to.
        const nn::g3d::ResShadingModel* mResShadingModel;  // 0x08
        /// The shader program that matches the variation key.
        const nn::g3d::ResShaderProgram* mResShaderProgram;  // 0x10
        /// The extended shader program of the material, or null if there is none yet.
        G3dResShaderProgramEx* mShaderProgram;  // 0x18
    };

    void initialize(G3dResModelEx* model, nn::g3d::ResMaterial* res_material, sead::Heap* heap1,
                    sead::Heap* heap2);
    void setResMaterial(nn::g3d::ResMaterial* res_material);
    void bindShader(const nn::g3d::ResShadingModel* shading_model, sead::Heap* heap1,
                    sead::Heap* heap2);
    void updateDependShader(G3dResModelEx* model, IModelResourceCallback* callback);
    /// Writes the averages of the shader statistics of the shapes drawn with the material to the
    /// material's uniform block.
    void updateResUBO(f32 stat0, f32 stat1, f32 stat2, f32 stat3);

    /// Searches the shader program that matches the variation key of the material and stores it,
    /// together with its extended shader program, in `result`.
    void searchResShaderProgram(ShaderSearchResult* result, ModelShaderVariationKey* key,
                                ModelEnum::ShaderAssignType assign_type, int variation,
                                const G3dResShapeEx* shape) const;

    /// Stores the material object built from the wrapped material in `buffer` and returns its size.
    u64 setupMaterialObj(MemBuffer* buffer);
    /// Copies the material object into a graphics memory pool and returns its size.
    u64 setupMaterialObjBlock(nn::gfx::MemoryPool* memory_pool, u64 offset);

    /// The amount of memory the bound material object needs.
    u32 getMemorySize() const { return mMemorySize; }

    /// The material of the wrapped file.
    nn::g3d::ResMaterial* getResMaterial() const { return mResMaterial; }

    s16 getParamIndex(ParamIndex param) const { return mParamIndices[param]; }

    u32 getFlags() const { return mShader.getShaderOptionFlags(); }
    void setFlags(u32 flags) { mShader.setShaderOptionFlags(flags); }

    /// The render state that was built from the material's render info.
    const ModelRenderState& getRenderState() const { return mRenderState; }

    /// The shading model object of the material, or null if the material has no assign type `type`.
    nn::g3d::ShadingModelObj* getShadingModelObj(ModelEnum::ShaderAssignType type) const;

    /// Returns the value the material sets the shader option named `name` to, or null if the
    /// material does not set that option.
    const char* getShaderOption(const sead::SafeString& name) const;
    /// Returns whether the material sets the shader option named `name` to a non-zero value.
    bool isShaderOptionBool(const sead::SafeString& name) const;

private:
    friend class ModelDynamicEnvInfo;

    /// The shader parameter indices of the material's dependent parameters.
    s16 mParamIndices[ParamIndex_Num];   // 0x08
    nn::g3d::ResMaterial* mResMaterial;  // 0x10
    /// The shader of the material. The shader state is cached by the material and refreshed by
    /// the const functions that query the shader program of the material.
    mutable ModelShader mShader;  // 0x18
    /// The render state that was built from the material's render info.
    ModelRenderState mRenderState;  // 0x298
    /// The material object built from the wrapped material by setupMaterialObj.
    nn::g3d::MaterialObj mMaterialObj;  // 0x320
    /// The GPU address of the material's block buffer. So far only the constructor
    /// zero-initializes it; no decompiled function reads or writes it yet.
    agl::GPUMemAddrBase mBlockBuffer;  // 0x3a0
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

    // The members are private, so the offset assertions have to live in a member function body.
    static void checkLayout() {
        static_assert(offsetof(G3dResMaterialEx, mMaterialObj) == 0x320,
                      "G3dResMaterialEx material object offset mismatch");
        static_assert(offsetof(G3dResMaterialEx, mBlockBuffer) == 0x3a0,
                      "G3dResMaterialEx block buffer offset mismatch");
        static_assert(offsetof(G3dResMaterialEx, mUniformBlock) == 0x3b8,
                      "G3dResMaterialEx uniform block offset mismatch");
    }
};
KSYS_CHECK_SIZE_NX150(G3dResMaterialEx, 0x440);

}  // namespace gsys
