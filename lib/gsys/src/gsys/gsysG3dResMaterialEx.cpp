#include "gsys/gsysG3dResMaterialEx.h"

#include <prim/seadSafeString.h>
#include <prim/seadStringUtil.h>

#include <nn/g3d/ResMaterialData.h>
#include <nn/g3d/ResMaterialShaderKey.h>
#include <nn/util/util_ResDic.h>

namespace gsys {

u64 G3dResMaterialEx::calcRequiredMemorySize(const nn::g3d::ResMaterial* res_material) {
    return sizeof(G3dResMaterialEx);
}

void G3dResMaterialEx::setResMaterial(nn::g3d::ResMaterial* res_material) {
    mResMaterial = res_material;
    reinterpret_cast<nn::g3d::ResMaterialData*>(res_material)->mEx = this;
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

}  // namespace gsys
