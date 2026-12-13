#include "Game/Actor/AI/behaviorSetLocalBoneOffsetRandom.h"

#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

SetLocalBoneOffsetRandom::SetLocalBoneOffsetRandom(const InitArg& arg) : Behavior(arg) {}

SetLocalBoneOffsetRandom::~SetLocalBoneOffsetRandom() = default;

// NON_MATCHING: identical logic; the compiler hoists the address of the bone name and schedules
// the first loads of the global random state and of the translation bounds in a different order,
// which only changes the first few instructions.
bool SetLocalBoneOffsetRandom::init_([[maybe_unused]] sead::Heap* heap) {
    const sead::SafeString& bone_name = mBoneName;

    sead::Vector3f trans;
    trans.x = sead::GlobalRandom::instance()->getF32Range(mTransOffsetMin->x, mTransOffsetMax->x);
    trans.y = sead::GlobalRandom::instance()->getF32Range(mTransOffsetMin->y, mTransOffsetMax->y);
    trans.z = sead::GlobalRandom::instance()->getF32Range(mTransOffsetMin->z, mTransOffsetMax->z);

    sead::Vector3f rot;
    rot.x = sead::GlobalRandom::instance()->getF32Range(mRotOffsetMin->x, mRotOffsetMax->x);
    rot.y = sead::GlobalRandom::instance()->getF32Range(mRotOffsetMin->y, mRotOffsetMax->y);
    rot.z = sead::GlobalRandom::instance()->getF32Range(mRotOffsetMin->z, mRotOffsetMax->z);

    mBoneHandle.setName(bone_name);
    mBoneHandle.getMtx().makeRT(rot, trans);
    return true;
}

void SetLocalBoneOffsetRandom::enter() {
    mActor->boneHandleStuff(&mBoneHandle, false);
}

void SetLocalBoneOffsetRandom::calc() {}

void SetLocalBoneOffsetRandom::leave() {
    mActor->unbindBoneHandle(&mBoneHandle);
}

void SetLocalBoneOffsetRandom::loadParams() {
    getString(&mBoneName, "BoneName");
    getVec3Static(&mTransOffsetMax, "TransOffsetMax");
    getVec3Static(&mTransOffsetMin, "TransOffsetMin");
    getVec3Static(&mRotOffsetMax, "RotOffsetMax");
    getVec3Static(&mRotOffsetMin, "RotOffsetMin");
}

}  // namespace uking::behavior
