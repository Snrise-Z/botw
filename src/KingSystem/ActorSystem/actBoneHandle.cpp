#include "KingSystem/ActorSystem/actBoneHandle.h"
#include <cstring>

namespace ksys::act {

BoneHandle::BoneHandle() {
    memcpy(&mMtx, &sead::Matrix34f::ident, sizeof(mMtx));
    memcpy(&mScale, &sead::Vector3f::ones, sizeof(mScale));
}

BoneHandle::~BoneHandle() {}

void BoneHandle::setName(const sead::SafeString& name) {
    if (mIsBound)
        return;

    mName = name;
    mKey.getKey().reset();
}

}  // namespace ksys::act
