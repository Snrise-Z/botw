#include "gsys/gsysPartialSkeletalAnmBase.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <prim/seadLongBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>

// nn::g3d::ModelNW exposes the NintendoWare model object, so the skeleton resources it works with
// have to come from the same headers.
#include <nn/g3d/g3d_ResSkeleton.h>
#include <nn/g3d/g3d_SkeletalAnimObj.h>
#include <nn/g3d/g3d_SkeletonObj.h>

#include "gsys/gsysModel.h"
#include "gsys/gsysModelNW.h"

namespace gsys {

void PartialSkeletalAnmBase::initialize(s32 num, sead::Heap* heap) {
    if (num >= 1) {
        s8* flags = new (heap, 8, std::nothrow) s8[num]();
        if (flags != nullptr)
            mBindFlags = sead::Buffer<s8>(num, flags);
    }

    initializeImpl_(num, heap);
}

void PartialSkeletalAnmBase::apply(s32 index, const nn::g3d::ResSkeleton* skeleton,
                                   nn::g3d::SkeletalAnimObj* obj) const {
    const s8* bind_flags = mBindFlags.getBufferPtr();
    u32 num = mBindFlagIndex;
    if (static_cast<u32>(mBindFlags.size()) < num)
        num = static_cast<u32>(mBindFlags.size());
    for (u32 i = 0; i != num; ++i) {
        const BoneAccessKey& key = getBoneAccessKeyImpl_(i);
        if (!key.isValid() || key.model_unit_index != index)
            continue;

        const s8 bind_flag = bind_flags[i];
        const auto flag = static_cast<nn::g3d::AnimObj::BindFlag>(bind_flag & 0x7f);
        if (bind_flag < 0)
            obj->SetBindFlag(skeleton, key.bone_index, flag);
        else
            obj->SetBindFlagImpl(key.bone_index, flag);
    }

    mStateFlags &= ~1;
}

// NON_MATCHING: the original inlines sead::LongBitFlag<1024>::setBit/resetBit with a range guard on
// the bone index that this repository's sead inline does not emit; the flag writes and the mask
// they use are identical, only those range guards and the scheduling they cause differ.
void PartialSkeletalAnmBase::enumratePartialResultBone(
    Model* model, sead::Buffer<sead::LongBitFlag<1024>>* flags) const {
    for (s32 i = 0; i < model->getUnits().size(); ++i) {
        flags->get(i)->makeAllOne();

        const ModelNW* unit = sead::DynamicCast<ModelNW>(model->getUnits()[i]->mModelUnit);
        const nn::g3d::SkeletonObj* skeleton_obj = unit->getSkeletonObj();
        u32 num = mBindFlagIndex;
        if (static_cast<u32>(mBindFlags.size()) < num)
            num = static_cast<u32>(mBindFlags.size());
        const s8* bind_flags = mBindFlags.getBufferPtr();

        for (u32 j = 0; j != num; ++j) {
            const BoneAccessKey& key = getBoneAccessKeyImpl_(j);
            if (i != key.model_unit_index)
                continue;

            const s32 bone_index = key.bone_index;
            s32 end_bone_index = bone_index + 1;
            if (bind_flags[j] < 0)
                end_bone_index = skeleton_obj->GetRes()->GetBranchEndIndex(bone_index);

            for (s32 bone = bone_index; bone < end_bone_index; ++bone) {
                sead::LongBitFlag<1024>* flag = flags->get(i);
                if (bind_flags[j] & nn::g3d::AnimObj::BIND_FLAG_ADD)
                    flag->resetBit(bone);
                else
                    flag->setBit(bone);
            }
        }
    }
}

}  // namespace gsys
