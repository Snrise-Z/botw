#include "Game/Actor/AI/behaviorSetLocalBoneOffset.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

SetLocalBoneOffset::SetLocalBoneOffset(const InitArg& arg) : Behavior(arg) {}

SetLocalBoneOffset::~SetLocalBoneOffset() = default;

bool SetLocalBoneOffset::init_(sead::Heap*) {
    const auto& bone_name = mBoneName;
    const auto& trans = *mTransOffset;
    const auto& rot = *mRotOffset;
    mBoneHandle.setName(bone_name);
    mBoneHandle.getMtx().makeRT(rot, trans);
    return true;
}

void SetLocalBoneOffset::enter() {
    mActor->boneHandleStuff(&mBoneHandle, false);
}

void SetLocalBoneOffset::calc() {}

void SetLocalBoneOffset::leave() {
    mActor->unbindBoneHandle(&mBoneHandle);
}

void SetLocalBoneOffset::loadParams() {
    getString(&mBoneName, "BoneName");
    getVec3Static(&mTransOffset, "TransOffset");
    getVec3Static(&mRotOffset, "RotOffset");
}

}  // namespace uking::behavior
