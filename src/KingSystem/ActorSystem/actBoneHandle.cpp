#include "KingSystem/ActorSystem/actBoneHandle.h"
#include <cstring>

namespace ksys::act {

BoneHandle::BoneHandle() {
    memcpy(&mMtx, &sead::Matrix34f::ident, sizeof(mMtx));
    memcpy(&mScale, &sead::Vector3f::ones, sizeof(mScale));
}

// NON_MATCHING: clang emits an out-of-line call to ~BoneHandleBase in place of the inlined
// base-class vtable store the original has; the two are semantically the same.
BoneHandle::~BoneHandle() {}

void BoneHandle::setName(const sead::SafeString& name) {
    if (mIsBound)
        return;

    mName = name;
    mKey.getKey().reset();
}

}  // namespace ksys::act
