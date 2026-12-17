#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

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
    void updateResUBO(float f0, float f1, float f2, float f3);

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

private:
    friend class ModelDynamicEnvInfo;

    // The rest of the material is not modelled yet.
    s16 mZPrePassID;  // 0x08
    /// The shader parameter index of the material's vector parameter set while binding.
    s16 mVector4ParamIndex;  // 0x0a
    /// The shader parameter index of the second vector parameter set while binding.
    s16 mVector4ParamIndex2;  // 0x0c
    /// The shader parameter index of the material's cross-fade alpha.
    s16 mXluAlphaParamIndex;             // 0x0e
    nn::g3d::ResMaterial* mResMaterial;  // 0x10
    u8 _18[0xe0 - 0x18];
    /// Material flags used while setting up the render state and the pass.
    u32 mFlags;            // 0xe0
    u8 _e4[0x298 - 0xe4];  // 0xe4
    /// The render state that was built from the material's render info.
    ModelRenderState mRenderState;  // 0x298
    u8 _328[0x434 - 0x328];
    u32 mMemorySize;  // 0x434
    u8 _438[0x440 - 0x438];
};
KSYS_CHECK_SIZE_NX150(G3dResMaterialEx, 0x440);

}  // namespace gsys
