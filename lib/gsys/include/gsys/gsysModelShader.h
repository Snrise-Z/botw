#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <nn/gfx/gfx_MemoryPool.h>

#include <common/aglGPUMemBlock.h>

#include <nn/g3d/g3d_ShaderSelector.h>
#include <nn/g3d/g3d_ShadingModelObj.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelEnum.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class MaterialObj;
class ResModel;
class ResShadingModel;
}  // namespace nn::g3d

namespace gsys {

class G3dResMaterialEx;
class IModelShaderCallback;

/// The shader state of a material: the shading model the shader is bound to, the selector its
/// shader program is searched with and the static shader options of the material.
class ModelShader : public sead::hostio::Node {
public:
    ModelShader();
    virtual ~ModelShader();

    /// Releases the block buffer of the bound shading model.
    void cleanUp();

    /// Binds the material to \a shading_model and builds the block buffer the shading model
    /// object and the shader selector need.
    void setShadingModel(const nn::g3d::ResShadingModel* shading_model, G3dResMaterialEx* material,
                         sead::Heap* heap1, sead::Heap* heap2);
    /// Rebuilds the shading model object, the shader selector and the assign type masks.
    void initialize(const nn::g3d::ResShadingModel* shading_model, sead::Heap* heap1,
                    sead::Heap* heap2);
    /// Evaluates the static shader options of the material and stores their bits.
    void calcShaderOption(nn::g3d::ResModel* res_model, G3dResMaterialEx* material,
                          IModelShaderCallback* callback);
    /// Clears the static shader option bits.
    void clearShaderOption();
    /// Copies the shader parameters of the shading model into \a material_obj.
    void fillMaterialUniformBlock(nn::g3d::MaterialObj* material_obj) const;
    /// Whether the shading model requires the shader program to keep its fixed locations.
    bool isFixedLocation() const;

    /// The name of the shader option that selects the vertex skin weight.
    static const char* getVtxSkinWeightName();
    /// The name of the shader option that selects the shader assign type.
    static const char* getAssignID();
    /// The name of the shader option that selects the assign variation.
    static const char* getAssignVariationID();

    /// The name of \a type, or the name of the fallback type if the shading model does not have
    /// that assign type.
    const char* getValidAssignName(ModelEnum::ShaderAssignType type) const;

    /// The shading model resource the shader is bound to, or null if none is bound.
    const nn::g3d::ResShadingModel* getResShadingModel() const {
        return mShadingModelObj.getResShadingModel();
    }

    /// The shading model object of the shader.
    nn::g3d::ShadingModelObj& getShadingModelObj() { return mShadingModelObj; }
    const nn::g3d::ShadingModelObj& getShadingModelObj() const { return mShadingModelObj; }
    /// The selector the shader program of the material is searched with.
    nn::g3d::ShaderSelector& getShaderSelector() { return mShaderSelector; }
    const nn::g3d::ShaderSelector& getShaderSelector() const { return mShaderSelector; }

    /// The bits of the shader assign types the shading model supports.
    u32 getAssignTypeMask() const { return mAssignTypeMask; }
    /// The bits of the assign variations the shading model supports.
    u8 getAssignVariationMask() const { return mAssignVariationMask; }
    /// Whether the shading model supports the assign variation \a variation.
    bool isAssignVariationValid(s32 variation) const {
        return (mAssignVariationMask & (1 << variation)) != 0;
    }

    /// The static shader option bits of the material.
    u32 getShaderOptionFlags() const { return mShaderOptionFlags; }
    void setShaderOptionFlags(u32 flags) { mShaderOptionFlags = flags; }

private:
    nn::g3d::ShadingModelObj mShadingModelObj;  // 0x08
    nn::g3d::ShaderSelector mShaderSelector;    // 0x90
    /// The bits of the shader assign types the shading model supports.
    u32 mAssignTypeMask;  // 0xc0
    /// The bits of the assign variations the shading model supports.
    u8 mAssignVariationMask;  // 0xc4
    u8 _c5[3];                // 0xc5
    /// The static shader option bits of the material.
    u32 mShaderOptionFlags;  // 0xc8
    u8 _cc[4];               // 0xcc
    /// The block the block buffer of the shading model object is allocated in.
    agl::GPUMemBlock<u8> mDefaultBlock;  // 0xd0
    /// The amount of memory the shading model object and the shader selector need.
    u32 mMemorySize;  // 0x108
    u8 _10c[4];       // 0x10c
    /// The blocks the block buffer of the shading model object is allocated in.
    agl::GPUMemBlock<u8>* mBlocks[8];  // 0x110
    /// The index of the block that is currently used, or -1 if none is.
    s32 mBlockNum;                    // 0x150
    u8 _154[4];                       // 0x154
    sead::Heap* mHeap;                // 0x158
    nn::gfx::MemoryPool mMemoryPool;  // 0x160
};
KSYS_CHECK_SIZE_NX150(ModelShader, 0x280);

}  // namespace gsys
