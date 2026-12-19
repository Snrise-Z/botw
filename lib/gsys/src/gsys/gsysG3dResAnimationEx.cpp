#include "gsys/gsysG3dResAnimationEx.h"

#include <codec/seadHashCRC32.h>
#include <prim/seadSafeString.h>

#include <nn/g3d/g3d_AnimFrameCache.h>
#include <nn/g3d/g3d_ResAnimCurve.h>
#include <nn/g3d/g3d_ResMaterialAnimData.h>
#include <nn/g3d/g3d_ResPerMaterialAnim.h>

namespace gsys {

G3dResAnimationEx::G3dResAnimationEx() : mNameHash(0) {}

void G3dResAnimationEx::updateNameHash(const sead::SafeStringBase<char>& name) {
    mName = name.cstr();
    mNameHash = sead::HashCRC32::calcStringHash(name.cstr());
}

s32 G3dResAnimationEx::getTextureNameList(f32 frame, const char** out_names, s32) const {
    const auto* res_data = static_cast<const nn::g3d::ResMaterialAnimData*>(mResAnimation);

    s32 count = 0;
    for (s32 i = 0; i < res_data->mMaterialCount; ++i) {
        const nn::g3d::ResPerMaterialAnim& material = res_data->mPerMaterialAnims[i];
        const nn::g3d::ResPerMaterialAnim::TexturePatternAnim* texture =
            material.mTexturePatternAnims;
        for (s32 j = 0; j < material.mTextureCount; ++j, ++texture) {
            s32 pattern_index;
            if (texture->mCurveIndex == 0xffff) {
                pattern_index =
                    material.mTexturePatternConstants[texture->mConstantIndex].mPatternIndex;
            } else {
                const nn::g3d::ResAnimCurve& curve = material.mCurves[texture->mCurveIndex];
                nn::g3d::AnimFrameCache frame_cache;
                pattern_index = curve.EvaluateInt(frame, &frame_cache);
            }

            if (pattern_index == -1)
                continue;

            const char* name = res_data->mTextureNameArray[pattern_index]->GetData();

            bool is_duplicate = false;
            for (s32 k = 0; k < count; ++k) {
                if (sead::SafeStringBase<char>(name) == out_names[k]) {
                    is_duplicate = true;
                    break;
                }
            }

            if (!is_duplicate)
                out_names[count++] = name;
        }
    }
    return count;
}

bool G3dResAnimationEx::getMaterialAnmTypeBySuffix(const sead::SafeStringBase<char>& name,
                                                   MaterialAnmType* out_type,
                                                   sead::BufferedSafeStringBase<char>* out_name) {
    const s32 suffix_offset = name.calcLength() - 3;

    if (suffix_offset >= 0) {
        const sead::SafeStringBase<char> suffix(name.cstr() + suffix_offset);
        if (suffix == "fsp")
            *out_type = MaterialAnmType::Fsp;
        else if (suffix == "fcl")
            *out_type = MaterialAnmType::Fcl;
        else if (suffix == "fts")
            *out_type = MaterialAnmType::Fts;
        else if (suffix == "ftp")
            *out_type = MaterialAnmType::Ftp;
        else if (suffix == "fvb")
            *out_type = MaterialAnmType::Fvb;
        else if (suffix == "fvm")
            *out_type = MaterialAnmType::Fvm;
        else
            return false;

        s32 name_length = suffix_offset;
        const char separator = name.cstr()[suffix_offset - 1];
        if (separator == '_' || separator == '.')
            name_length = suffix_offset - 1;

        if (out_name)
            out_name->copy(name.cstr(), name_length);

        return true;
    }

    return false;
}

}  // namespace gsys
