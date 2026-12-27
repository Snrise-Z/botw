#include "KingSystem/Physics/Rig/physBoneChain.h"

namespace ksys::phys {

BoneChain::~BoneChain() {
    mBones.freeBuffer();
}

BoneChain* BoneChain::create(sead::Heap* heap, const InitArg& arg) {
    auto* chain = new (heap, 8) BoneChain;
    if (chain && !chain->init(heap, arg)) {
        delete chain;
        return nullptr;
    }
    return chain;
}

void BoneChain::updateAccumulatedMatrices(s32 start_index) {
    sead::Matrix34f accumulated;
    accumulated = getAccumulatedMatrix(start_index - 1);
    for (s32 i = start_index; i < mBones.size(); ++i) {
        auto& bone = mBones[i];
        accumulated.setMul(accumulated, bone.local);
        bone.accumulated = accumulated;
    }
}

}  // namespace ksys::phys
