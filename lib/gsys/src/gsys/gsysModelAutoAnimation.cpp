#include "gsys/gsysModelAutoAnimation.h"

#include <nn/g3d/g3d_ResFile.h>

namespace gsys {

namespace {

/// Returns true if the animation name starts with the given pattern.
bool anmNameStartsWith(const nn::util::BinPtrToString& name,
                       const sead::SafeStringBase<char>& pattern) {
    const char* pattern_c = pattern.cstr();
    const char* name_c = name.Get()->GetData();
    while (*pattern_c != '\0') {
        if (*name_c != *pattern_c)
            return false;
        ++name_c;
        ++pattern_c;
    }
    return true;
}

}  // namespace

ModelAutoAnimation::InitArg::InitArg() : mNumAnims(0) {}

// NON_MATCHING: the compiler zero-extends the compared string characters at the point of use
// instead of masking them beforehand and assigns the temporary pointers to different registers, so
// the function is slightly shorter. The logic is identical.
void ModelAutoAnimation::InitArg::setResource(nn::g3d::ResFile* file, nn::g3d::ResModel* model) {
    const char* model_name =
        reinterpret_cast<const nn::g3d::ResModelData*>(model)->mName.Get()->GetData();

    sead::FormatFixedSafeString<1024> auto_anm("%s_auto", model_name);
    sead::FormatFixedSafeString<1024> auto_anm_cap("%s_Auto", model_name);
    sead::FormatFixedSafeString<1024> random_anm("%s_random", model_name);
    sead::FormatFixedSafeString<1024> random_anm_cap("%s_Random", model_name);

    for (s32 i = 0; i < file->mSkeleAnimCount; ++i) {
        auto* anim = &reinterpret_cast<nn::g3d::ResSkeletalAnimData*>(file->mSkeleAnimOffset)[i];
        const bool is_random = anmNameStartsWith(anim->mName, random_anm) ||
                               anmNameStartsWith(anim->mName, random_anm_cap);
        if (anmNameStartsWith(anim->mName, auto_anm) ||
            anmNameStartsWith(anim->mName, auto_anm_cap) || is_random) {
            mIsRandomAnm[mNumAnims < 128 ? mNumAnims : 0] = is_random;
            ++mNumAnims;
            mSkeletalAnims.pushBack(reinterpret_cast<nn::g3d::ResSkeletalAnim*>(anim));
        }
    }

    for (s32 i = 0; i < file->mMatAnimCount; ++i) {
        auto* anim = &reinterpret_cast<nn::g3d::ResMaterialAnimData*>(file->mMatAnims)[i];
        const bool is_random = anmNameStartsWith(anim->mName, random_anm) ||
                               anmNameStartsWith(anim->mName, random_anm_cap);
        if (anmNameStartsWith(anim->mName, auto_anm) ||
            anmNameStartsWith(anim->mName, auto_anm_cap) || is_random) {
            mIsRandomAnm[mNumAnims < 128 ? mNumAnims : 0] = is_random;
            ++mNumAnims;
            mMaterialAnims.pushBack(reinterpret_cast<nn::g3d::ResMaterialAnim*>(anim));
        }
    }

    for (s32 i = 0; i < file->mBoneAnimCount; ++i) {
        auto* anim =
            &reinterpret_cast<nn::g3d::ResBoneVisibilityAnimData*>(file->mBoneVisiOffset)[i];
        const bool is_random = anmNameStartsWith(anim->mName, random_anm) ||
                               anmNameStartsWith(anim->mName, random_anm_cap);
        if (anmNameStartsWith(anim->mName, auto_anm) ||
            anmNameStartsWith(anim->mName, auto_anm_cap) || is_random) {
            mIsRandomAnm[mNumAnims < 128 ? mNumAnims : 0] = is_random;
            ++mNumAnims;
            mBoneVisAnims.pushBack(reinterpret_cast<nn::g3d::ResBoneVisibilityAnim*>(anim));
        }
    }
}

}  // namespace gsys
