#include <g3d/aglModelShaderSampler.h>

#include <cstring>
#include <g3d/aglMaterialObj.h>
#include <g3d/aglResMaterial.h>
#include <g3d/aglShaderUtilG3D.h>
#include <nn/g3d/g3d_ResMaterialData.h>
#include <nn/gfx/gfx_ResTexture.h>

namespace agl::g3d {

namespace {

// As in agl::g3d::ResMaterial, the resource is the model's ResMaterialData block.
const nn::g3d::ResMaterialData* getMaterialData(const nn::g3d::ResMaterial* material) {
    return reinterpret_cast<const nn::g3d::ResMaterialData*>(material);
}

void loadSampler(DrawContext* draw_context, const ShaderLocation& location,
                 const nn::g3d::ResMaterial* material, u8 sampler_index,
                 const nn::gfx::ResTexture* texture) {
    if (!texture)
        return;
    const auto sampler = getMaterialData(material)->mSamplerIdArray[sampler_index];
    const auto descriptor = texture->ToData().userDescriptorSlot.value;
    ShaderUtilG3D::load(draw_context, location, u32(sampler), u32(descriptor));
}

}  // namespace

void ModelShaderSampler::activate(DrawContext* draw_context,
                                  const nn::g3d::MaterialObj* material_obj) const {
    for (s32 i = 0; i < mNumEntries; ++i) {
        const auto& entry = mEntries[i];
        const auto* texture = MaterialObj::GetResTexture(material_obj, entry.mSamplerIndex);
        loadSampler(draw_context, entry.mLocation, mResMaterial, entry.mSamplerIndex, texture);
    }
}

void ModelShaderSampler::activate(DrawContext* draw_context,
                                  const nn::g3d::MaterialObj* material_obj,
                                  const nn::gfx::ResTexture** textures) const {
    for (s32 i = 0; i < mNumEntries; ++i) {
        const auto& entry = mEntries[i];
        const auto* texture = MaterialObj::GetResTexture(material_obj, entry.mSamplerIndex);
        if (textures[entry.mSamplerIndex])
            texture = textures[entry.mSamplerIndex];
        loadSampler(draw_context, entry.mLocation, mResMaterial, entry.mSamplerIndex, texture);
    }
}

void ModelShaderSampler::activate(DrawContext* draw_context,
                                  const nn::g3d::ResMaterial* material) const {
    for (s32 i = 0; i < mNumEntries; ++i) {
        const auto& entry = mEntries[i];
        const auto* texture = ResMaterial::GetTexture(material, entry.mSamplerIndex);
        loadSampler(draw_context, entry.mLocation, mResMaterial, entry.mSamplerIndex, texture);
    }
}

// NON_MATCHING: The compiler loads the two four-byte shader locations in reverse order
// and swaps the operands of the equality comparison.
bool ModelShaderSampler::isEqual(const ModelShaderSampler& other) const {
    if (mNumEntries != other.mNumEntries)
        return false;
    for (s32 i = 0; i < mNumEntries; ++i) {
        const auto& lhs = mEntries[i];
        const auto& rhs = other.mEntries[i];
        if (&getMaterialData(mResMaterial)->mSamplerArray[lhs.mSamplerIndex] !=
            &getMaterialData(other.mResMaterial)->mSamplerArray[rhs.mSamplerIndex])
            return false;
        if (std::memcmp(&lhs.mLocation, &rhs.mLocation, sizeof(ShaderLocation)) != 0)
            return false;
    }
    return true;
}

}  // namespace agl::g3d
