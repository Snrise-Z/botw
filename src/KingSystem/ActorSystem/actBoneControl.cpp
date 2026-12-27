#include "KingSystem/ActorSystem/actBoneControl.h"

namespace ksys::act {

BoneControl::BoneControl(Actor* actor) : mActor(actor), mSpine(actor), mEyeball(actor) {}

// NON_MATCHING: Clang shares the two stores between the configured ratio and the fallback.
// The same bits reach both fields, with the input read only when both controls are enabled.
void BoneControl::setNeckAndEyeRatio(const f32& ratio) {
    if (mSpine.isEnabled() && mEyeball.isEnabled())
        mSavedNeckAndEyeRatio = ratio;
    else
        mSavedNeckAndEyeRatio = mSpine.isEnabled() ? 1.0f : 0.0f;
    mNeckAndEyeRatio = mSavedNeckAndEyeRatio;
}

bool BoneControl::initSpine(const res::BoneControl::Spine& settings, sead::Heap* heap) {
    return mSpine.init(settings, heap);
}

bool BoneControl::initEyeball(const res::BoneControl::EyeBall& settings, sead::Heap* heap) {
    return mEyeball.init(settings, heap);
}

}  // namespace ksys::act
