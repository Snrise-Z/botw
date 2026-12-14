#include "gsys/gsysPartialSkeletalAnmEx.h"

#include <basis/seadNew.h>
#include <new>

#include "gsys/gsysModel.h"

namespace gsys {

PartialSkeletalAnmEx::PartialSkeletalAnmEx() {}

PartialSkeletalAnmEx::~PartialSkeletalAnmEx() {
    mBoneAccessKeys.freeBuffer();
}

void PartialSkeletalAnmEx::initializeImpl_(s32 num, sead::Heap* heap) {
    if (num < 1)
        return;

    BoneAccessKeyEx* keys = new (heap, 8, std::nothrow) BoneAccessKeyEx[num];
    if (keys != nullptr)
        mBoneAccessKeys = sead::Buffer<BoneAccessKeyEx>(num, keys);
}

BoneAccessKey& PartialSkeletalAnmEx::getBoneAccessKeyImpl_(s32 index) {
    return mBoneAccessKeys[index].getKey();
}

const BoneAccessKey& PartialSkeletalAnmEx::getBoneAccessKeyImpl_(s32 index) const {
    return mBoneAccessKeys[index].getKey();
}

// NON_MATCHING: the same search call, buffer stores and state flag update are emitted; only the
// instruction order and the temporary chosen for the reloaded bind flag index differ.
bool PartialSkeletalAnmEx::setBindFlag(const Model& model, const sead::SafeString& name,
                                       nn::g3d::AnimObj::BindFlag flag) {
    const bool result = mBoneAccessKeys[mBindFlagIndex].search(&model, name);
    mBindFlags[mBindFlagIndex++] = static_cast<u8>(flag) & 0x7f;
    mStateFlags |= 1;
    return result;
}

// NON_MATCHING: the same search call, buffer stores and state flag update are emitted; only the
// instruction order and the temporary chosen for the reloaded bind flag index differ.
bool PartialSkeletalAnmEx::setBindFlagRecursible(const Model& model, const sead::SafeString& name,
                                                 nn::g3d::AnimObj::BindFlag flag) {
    const bool result = mBoneAccessKeys[mBindFlagIndex].search(&model, name);
    mBindFlags[mBindFlagIndex++] = static_cast<u8>(flag) | 0x80;
    mStateFlags |= 1;
    return result;
}

}  // namespace gsys
