#include "gsys/gsysG3dResMaterialEx.h"

#include <detail/aglPrivateResource.h>
#include <nn/g3d/g3d_MaterialObj.h>
#include <nn/util/util_ResDic.h>
#include <prim/seadSafeString.h>
#include <prim/seadStringUtil.h>

#include <nn/g3d/g3d_ResMaterialData.h>
#include <nn/g3d/g3d_ResMaterialShaderKey.h>
#include <nn/g3d/g3d_ResShaderProgram.h>
#include <nn/g3d/g3d_ResShadingModel.h>

#include "gsys/gsysG3dResModelEx.h"
#include "gsys/gsysG3dResShaderProgramEx.h"
#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysIModelResourceCallback.h"
#include "gsys/gsysIModelShaderCallback.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelShaderArchive.h"
#include "gsys/gsysModelShaderVariationKey.h"
#include "gsys/gsysModelSharedResource.h"
#include "gsys/gsysORUtil.h"
#include "gsys/gsysResMaterialParamArea.h"

namespace gsys {

namespace {

/// The names of the dependent shader parameters of a material, in the order of
/// G3dResMaterialEx::ParamIndex.
const char* const cDependParamNames[G3dResMaterialEx::ParamIndex_Num] = {
    "gsys_point_light_color",
    "gsys_area_env_data0",
    "gsys_area_env_data1",
    "gsys_xlu_zprepass_alpha",
};

/// The names of the shader assign variations, addressed by their index.
const char* const cAssignVariationNames[] = {
    "0", "1",  "2",  "3",  "4",  "5",  "6",  "7",  "8",
    "9", "10", "11", "12", "13", "14", "15", "16", "17",
};

}  // namespace

G3dResMaterialEx::~G3dResMaterialEx() {
    reinterpret_cast<nn::g3d::ResMaterialData*>(mResMaterial)->mEx = nullptr;
}

u64 G3dResMaterialEx::calcRequiredMemorySize(const nn::g3d::ResMaterial* res_material) {
    return sizeof(G3dResMaterialEx);
}

void G3dResMaterialEx::setResMaterial(nn::g3d::ResMaterial* res_material) {
    mResMaterial = res_material;
    reinterpret_cast<nn::g3d::ResMaterialData*>(res_material)->mEx = this;
}

void G3dResMaterialEx::initialize(G3dResModelEx* model, nn::g3d::ResMaterial* res_material,
                                  sead::Heap* heap1, sead::Heap* heap2) {
    setResMaterial(res_material);

    mUniformBlock.declare(ModelSharedResource::instance()->mBlock2);
    mUniformBlock.create(heap1, 1, 1);

    mAreaEnvIndex = -1;
    mParamIndices[ParamIndex_PointLightColor] = -1;
    mParamIndices[ParamIndex_AreaEnvData0] = -1;
    mParamIndices[ParamIndex_AreaEnvData1] = -1;
    mParamIndices[ParamIndex_XluZPrePassAlpha] = -1;

    mShader.clearShaderOption();
    ORUtil::setNodeMetaIcon(this, ORUtil::Icon::Nw3DEditor3, heap2);
}

// NON_MATCHING: the stores that build the material object's initialize argument are interleaved
// differently, and the material resource is loaded later; the same argument is filled in and the
// same call is made.
void G3dResMaterialEx::bindShader(const nn::g3d::ResShadingModel* shading_model, sead::Heap* heap1,
                                  sead::Heap* heap2) {
    if (shading_model != nullptr)
        mShader.setShadingModel(shading_model, this, heap1, heap2);
    else
        mShader.cleanUp();

    nn::g3d::MaterialObj::InitializeArgument arg;
    arg.mResMaterial = mResMaterial;
    arg.mMaterialCount = 1;
    arg.mMemorySize = 0;
    arg.mBufferAlignment = 0;
    arg.CalculateMemorySize();
    mMemorySize = static_cast<u32>(arg.mMemorySize);
}

// NON_MATCHING: register allocation differs, the loop counter is widened to 64 bits, and the
// shader parameter entry index is folded into the entry table offset instead of being scaled
// afterwards; every load, store, call and comparison matches.
void G3dResMaterialEx::updateDependShader(G3dResModelEx* model, IModelResourceCallback* callback) {
    mAreaEnvIndex = -1;
    mParamIndices[ParamIndex_PointLightColor] = -1;
    mParamIndices[ParamIndex_AreaEnvData0] = -1;
    mParamIndices[ParamIndex_AreaEnvData1] = -1;
    mParamIndices[ParamIndex_XluZPrePassAlpha] = -1;

    mShader.clearShaderOption();
    mRenderState.update(this, callback);

    IModelShaderCallback* const shader_callback = ModelMgr::instance()->getShaderCallback();
    mShader.calcShaderOption(model->getResModel(), this, shader_callback);

    // The area environment index is only looked up if the material enables the area environment
    // shader options.
    if ((~getFlags() & 0x3) == 0) {
        const auto* params = reinterpret_cast<const ResMaterialParamArea*>(mResMaterial);
        const char* const name = "gsys_area_env_index_diffuse";
        const s32 index =
            params->pDic != nullptr ? params->pDic->FindIndex(name) : nn::util::ResDic::Npos;
        const s32 entry_offset = 16 * index;
        const u16 value_index =
            *reinterpret_cast<const u16*>(params->pEntryTable + 2 * entry_offset + 0x12);
        mAreaEnvIndex =
            static_cast<s8>(*reinterpret_cast<const f32*>(params->pValues + value_index));
    }

    // The parameter indices of the shader parameters the material depends on.
    for (s32 i = 0; i < ParamIndex_Num; ++i) {
        const auto* params = reinterpret_cast<const ResMaterialParamArea*>(mResMaterial);
        const nn::util::ResDic* const dic = params->pDic;
        const s32 index =
            dic != nullptr ? dic->FindIndex(cDependParamNames[i]) : nn::util::ResDic::Npos;
        mParamIndices[i] = static_cast<s16>(index);
    }

    if (shader_callback != nullptr)
        shader_callback->setupResMaterial(model, this);
}

// NON_MATCHING: the two failed checks are combined into one conditional set of the parse result
// instead of both branching to a shared `return false`, so the function is a few bytes shorter;
// every call, load and comparison matches.
bool G3dResMaterialEx::isShaderOptionBool(const sead::SafeString& name) const {
    const char* value = getShaderOption(name);
    if (value == nullptr)
        return false;

    s32 option;
    if (!sead::StringUtil::tryParseS32(&option, sead::SafeString(value),
                                       sead::StringUtil::CardinalNumber::BaseAuto))
        return false;

    return option != 0;
}

// NON_MATCHING: the statistics and the address share one stack slot as in the original, but the
// loads and stores that build the address are scheduled in a different order and use different
// registers; the address that is flushed is built from the same fields in the same way.
void G3dResMaterialEx::updateResUBO(f32 stat0, f32 stat1, f32 stat2, f32 stat3) {
    // The statistics are only alive for the setData_ call, so the address reuses their slot.
    {
        const f32 stats[4] = {stat0, stat1, stat2, stat3};
        mUniformBlock.setData_(mUniformBlock.mGpuAddr, 7, stats, 0, 1);
    }

    const agl::GPUMemAddrBase addr(mUniformBlock.mMemAddr, mUniformBlock.mViewIndex *
                                                               mUniformBlock.mViewStride *
                                                               mUniformBlock.mStride);
    addr.flushCPUCache(mUniformBlock.mSize);
}

// NON_MATCHING: register allocation differs, the assign variation mask is tested against the
// variation's bit directly instead of against its truncated byte value, and the first two result
// stores are emitted in the opposite order; every load, store, call and comparison matches.
void G3dResMaterialEx::searchResShaderProgram(ShaderSearchResult* result,
                                              ModelShaderVariationKey* key,
                                              ModelEnum::ShaderAssignType assign_type,
                                              int variation, const G3dResShapeEx* shape) const {
    result->mShader = &mShader;
    result->mResShadingModel = nullptr;
    result->mResShaderProgram = nullptr;
    result->mShaderProgram = nullptr;

    if (result->mShader->getResShadingModel() == nullptr)
        return;

    // The assign variation is only used if the shading model has that variation.
    const u8 variation_bit = mShader.getAssignVariationMask() & (1 << variation);

    key->pushBack(ModelShader::getVtxSkinWeightName(),
                  cAssignVariationNames[shape->getResShape()->mShapeFlags]);
    key->pushBack(ModelShader::getAssignID(), result->mShader->getValidAssignName(assign_type));
    key->pushBack(ModelShader::getAssignVariationID(),
                  cAssignVariationNames[variation_bit != 0 ? variation : 0]);

    result->mResShaderProgram = static_cast<const nn::g3d::ResShaderProgram*>(
        key->search(&result->mShader->getShaderSelector()));
    if (result->mResShaderProgram == nullptr) {
        // Materials without a matching variation fall back to the default variation.
        ModelShaderVariationKey default_key;
        result->mResShaderProgram = static_cast<const nn::g3d::ResShaderProgram*>(
            default_key.search(&result->mShader->getShaderSelector()));
        if (result->mResShaderProgram == nullptr)
            return;
    }

    result->mResShadingModel = result->mShader->getResShadingModel();

    const nn::g3d::ResShadingModel* const shading_model = result->mResShadingModel;
    if (shading_model->mEx != nullptr) {
        const auto* cache =
            static_cast<const ModelShaderArchive::ShaderProgramCache*>(shading_model->mEx);
        const s32 program_index = result->mResShaderProgram - shading_model->mPrograms;
        result->mShaderProgram = cache->mPrograms[program_index];
    }

    if (result->mShaderProgram == nullptr) {
        sead::Heap* const heap = agl::detail::PrivateResource::instance()->getDebugHeap();
        if (heap != nullptr) {
            auto* program = new (heap, 8) G3dResShaderProgramEx();
            result->mShaderProgram = program;
            program->update(result->mResShadingModel, result->mResShaderProgram, nullptr, false);
        }
    }
}

// NON_MATCHING: the mask test and the conditional select use their operands in the opposite order,
// so the same pointer is returned with the opposite condition.
auto G3dResMaterialEx::getShadingModelObj(ModelEnum::ShaderAssignType type) const
    -> nn::g3d::ShadingModelObj* {
    if ((mShader.getAssignTypeMask() & (1u << static_cast<s32>(type))) == 0)
        return nullptr;

    return &mShader.getShadingModelObj();
}

const char* G3dResMaterialEx::getShaderOption(const sead::SafeString& name) const {
    const auto* material = reinterpret_cast<const nn::g3d::ResMaterialData*>(mResMaterial);
    const nn::g3d::ResMaterialShaderKey* shader_key = material->mShaderKey;

    const char* option_name = name.cstr();

    const nn::util::ResDic* dic = shader_key->mShaderOptionDic;
    if (dic == nullptr)
        return nullptr;

    const s32 index = dic->FindIndex(option_name);
    if (index == nn::util::ResDic::Npos)
        return nullptr;

    return shader_key->mShaderOptionValues[index]->GetData();
}

}  // namespace gsys
