#include "gsys/gsysModelAutoAnimation.h"

#include <basis/seadNew.h>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include <nn/g3d/ModelObjResView.h>
#include <nn/g3d/SkeletalAnimObj.h>
#include <nn/g3d/g3d_BoneVisibilityAnimObj.h>
#include <nn/g3d/g3d_MaterialAnimObj.h>
#include <nn/g3d/g3d_ResFile.h>

#include "gsys/gsysModelNW.h"

namespace gsys {

namespace {

/// A random animation picks a frame from the range [0, min(end, cMaxRandomFrame)).
const f32 cMaxRandomFrame = 3600.0f;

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

ModelAutoAnimation::ModelAutoAnimation() : mSpeed(1.0f), mFlags(Flag::Enable) {}

// NON_MATCHING: register allocation only; the element pointer is kept in a register instead of
// being reloaded from the array after the buffer is freed. The destruction order and the calls are
// identical.
ModelAutoAnimation::~ModelAutoAnimation() {
    for (nn::g3d::AnimObj& obj : mAnims) {
        delete[] obj.mBuffer;
        delete &obj;
    }

    for (nn::g3d::SkeletalAnimObj& obj : mSkeletalAnims) {
        delete[] obj.mBuffer;
        delete &obj;
    }

    mSkeletalAnims.freeBuffer();
    mAnims.freeBuffer();
}

void ModelAutoAnimation::forceUpdate() {
    update_(mModel, 0.0f);
}

void ModelAutoAnimation::forceFrame(f32 frame) {
    for (nn::g3d::SkeletalAnimObj& obj : mSkeletalAnims)
        obj.mFrameCtrl->setFrame(frame);
}

// NON_MATCHING: register allocation and instruction scheduling only; this very large function is
// laid out in a different basic-block order. The constructed animation objects, the argument
// fields and the resulting arrays are identical.
void ModelAutoAnimation::initialize_(const InitArg& arg, ModelNW* model, sead::Heap* heap) {
    const s32 skeletal_num = arg.mSkeletalAnims.size();
    if (skeletal_num >= 1)
        mSkeletalAnims.allocBuffer(skeletal_num, heap, 8);

    const s32 other_num = arg.mMaterialAnims.size() + arg.mBoneVisAnims.size();
    if (other_num != 0)
        mAnims.allocBuffer(other_num, heap, 8);

    mModel = model;

    nn::g3d::ModelObj* model_obj = model->getModelObj();
    const auto* res_model = reinterpret_cast<const nn::g3d::ResModelData*>(
        reinterpret_cast<const nn::g3d::ModelObjResView*>(model_obj)->mResModel);

    s32 random_index = 0;

    for (s32 i = 0; i < skeletal_num; ++i) {
        nn::g3d::ResSkeletalAnim* res = arg.mSkeletalAnims[i];
        const bool is_random = arg.mIsRandomAnm[random_index < 128 ? random_index : 0];

        nn::g3d::SkeletalAnimObj* obj = new (heap, 8) nn::g3d::SkeletalAnimObj;

        nn::g3d::SkeletalAnimObj::InitializeArgument init_arg;
        const auto* res_data = reinterpret_cast<const nn::g3d::ResSkeletalAnimData*>(res);
        init_arg.mModelBoneCount = res_model->mSkeleton->mBoneCount;
        init_arg.mBoneCount = res_data->mBoneCount;
        init_arg.mFrameCount = res_data->mFrameCount < 0 ? -1 : res_data->mFrameCount;
        init_arg.mEnableFrameCache = 1;
        init_arg.mUseFrameCache = (~res_data->mFlags) & 1;
        init_arg.mEnableBoneBuffer = 0;
        init_arg.CalculateMemorySize();
        const u64 memory_size = init_arg.mMemorySize;
        void* buffer = new (heap, 0x10) u8[memory_size];
        obj->Initialize(init_arg, buffer, memory_size);
        obj->SetResource(res);
        obj->Bind(model_obj);

        if (is_random) {
            nn::g3d::AnimFrameCtrl* ctrl = obj->mFrameCtrl;
            const f32 max_frame = sead::Mathf::min(ctrl->mEnd, cMaxRandomFrame);
            ctrl->mFrame = ctrl->mCallback(max_frame * sead::GlobalRandom::instance()->getF32(),
                                           ctrl->mStart, ctrl->mEnd, ctrl->mArg);
        }

        mSkeletalAnims.pushBack(obj);
        ++random_index;
    }

    for (s32 i = 0; i < arg.mMaterialAnims.size(); ++i) {
        nn::g3d::ResMaterialAnim* res = arg.mMaterialAnims[i];
        const bool is_random = arg.mIsRandomAnm[random_index < 128 ? random_index : 0];

        nn::g3d::MaterialAnimObj* obj = new (heap, 8) nn::g3d::MaterialAnimObj;

        nn::g3d::MaterialAnimObj::InitializeArgument init_arg;
        const auto* res_data = reinterpret_cast<const nn::g3d::ResMaterialAnimData*>(res);
        init_arg.mMaterialCount = res_model->mMaterialCount;
        init_arg.mAnimCount = res_data->mMaterialCount;
        init_arg.mNodeCount = res_data->mShapeCount + res_data->mNodeCount;
        init_arg.mTextureCount = res_data->mTextureCount;
        init_arg.mFrameCount = res_data->mFrameCount;
        init_arg.mEnableFrameCache = 1;
        init_arg.mUseFrameCache = (~res_data->mFlags) & 1;
        init_arg.CalculateMemorySize();
        const u64 memory_size = init_arg.mMemorySize;
        void* buffer = new (heap, 8) u8[memory_size];
        obj->Initialize(init_arg, buffer, memory_size);
        obj->SetResource(res);
        obj->Bind(model_obj);

        if (is_random) {
            nn::g3d::AnimFrameCtrl* ctrl = obj->mFrameCtrl;
            const f32 max_frame = sead::Mathf::min(ctrl->mEnd, cMaxRandomFrame);
            ctrl->mFrame = ctrl->mCallback(max_frame * sead::GlobalRandom::instance()->getF32(),
                                           ctrl->mStart, ctrl->mEnd, ctrl->mArg);
        }

        mAnims.pushBack(obj);
        ++random_index;
    }

    for (s32 i = 0; i < arg.mBoneVisAnims.size(); ++i) {
        nn::g3d::ResBoneVisibilityAnim* res = arg.mBoneVisAnims[i];
        const bool is_random = arg.mIsRandomAnm[random_index < 128 ? random_index : 0];

        nn::g3d::BoneVisibilityAnimObj* obj = new (heap, 8) nn::g3d::BoneVisibilityAnimObj;

        nn::g3d::BoneVisibilityAnimObj::InitializeArgument init_arg;
        const auto* res_data = reinterpret_cast<const nn::g3d::ResBoneVisibilityAnimData*>(res);
        init_arg.mModelBoneCount = res_model->mSkeleton->mBoneCount;
        init_arg.mBoneCount = res_data->mBoneCount;
        init_arg.mFrameCount = res_data->mFrameCount;
        init_arg.mEnableFrameCache = 1;
        init_arg.mUseFrameCache = (~res_data->mFlags) & 1;
        init_arg.CalculateMemorySize();
        const u64 memory_size = init_arg.mMemorySize;
        void* buffer = new (heap, 8) u8[memory_size];
        obj->Initialize(init_arg, buffer, memory_size);
        obj->SetResource(res);
        obj->Bind(model_obj);

        if (is_random) {
            nn::g3d::AnimFrameCtrl* ctrl = obj->mFrameCtrl;
            const f32 max_frame = sead::Mathf::min(ctrl->mEnd, cMaxRandomFrame);
            ctrl->mFrame = ctrl->mCallback(max_frame * sead::GlobalRandom::instance()->getF32(),
                                           ctrl->mStart, ctrl->mEnd, ctrl->mArg);
        }

        mAnims.pushBack(obj);
        ++random_index;
    }

    update_(mModel, 0.0f);
}

// NON_MATCHING: register allocation and basic-block order only; the two arms of the model check
// are laid out in the opposite order. The logic and the memory accesses are identical.
void ModelAutoAnimation::update_(ModelNW* model, f32 dt) {
    if (!mFlags.isOn(Flag::Enable))
        return;

    const f32 delta = mSpeed * dt;
    nn::g3d::ModelObj* model_obj = model->getModelObj();

    if (!mFlags.isOn(Flag::PauseSkeletal)) {
        for (nn::g3d::SkeletalAnimObj& obj : mSkeletalAnims) {
            if (mModel == model) {
                obj.mFrameCtrl->mDelta = delta;
                obj.mFrameCtrl->calc();
                obj.Calculate();
            }
            obj.ApplyTo(model_obj);
        }
    }

    if (!mFlags.isOn(Flag::PauseMaterial)) {
        for (nn::g3d::AnimObj& obj : mAnims) {
            if (mModel == model) {
                obj.mFrameCtrl->mDelta = delta;
                obj.mFrameCtrl->calc();
                obj.Calculate();
            }
            obj.ApplyTo(model_obj);
        }

        mModel->mDisplayListDirtyMask =
            (mModel->mDisplayListDirtyMask & 0xf) | (((1 << mModel->mBufferNum) - 1) << 4);
    }
}

// NON_MATCHING: register allocation only; the arrays are walked with an element index instead of
// a byte offset and the destination pointer is kept in a register. The copied frames are
// identical.
void ModelAutoAnimation::copyFrameTo(ModelAutoAnimation* dest) const {
    for (s32 i = 0; i < mSkeletalAnims.size(); ++i)
        dest->mSkeletalAnims[i]->mFrameCtrl->setFrame(mSkeletalAnims[i]->mFrameCtrl->mFrame);

    for (s32 i = 0; i < mAnims.size(); ++i)
        dest->mAnims[i]->mFrameCtrl->setFrame(mAnims[i]->mFrameCtrl->mFrame);
}

}  // namespace gsys
