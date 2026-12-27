#include "Game/Actor/actBoneChainBoneHandle.h"

#include "KingSystem/Physics/Rig/physBoneChain.h"

namespace uking::act {

BoneChainBoneHandle::~BoneChainBoneHandle() {
    delete mBoneChain;
}

bool BoneChainBoneHandle::search(const gsys::Model* model) {
    mKey.search(model, mBoneName);
    return mKey.isValid();
}

}  // namespace uking::act
