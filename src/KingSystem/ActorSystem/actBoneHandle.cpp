#include "KingSystem/ActorSystem/actBoneHandle.h"
#include <cstring>

namespace ksys::act {

BoneHandleBase::~BoneHandleBase() {
#ifdef MATCHING_HACK_NX_CLANG
    // Prevent clang from eliminating the base class vtable store in derived destructors.
    asm("");
#endif
}

BoneHandle::BoneHandle() {
    memcpy(&mMtx, &sead::Matrix34f::ident, sizeof(mMtx));
    memcpy(&mScale, &sead::Vector3f::ones, sizeof(mScale));
}

// NON_MATCHING: the deleting destructor variant keeps a trailing store of the base class vtable,
// which the original eliminates; the barrier in ~BoneHandleBase inhibits dead store elimination.
BoneHandle::~BoneHandle() {}

void BoneHandle::setName(const sead::SafeString& name) {
    if (mIsBound)
        return;

    mName = name;
    mKey.getKey().reset();
}

}  // namespace ksys::act
