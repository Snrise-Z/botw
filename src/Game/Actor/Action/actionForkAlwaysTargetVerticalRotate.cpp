#include "Game/Actor/Action/actionForkAlwaysTargetVerticalRotate.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkAlwaysTargetVerticalRotate::ForkAlwaysTargetVerticalRotate(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkAlwaysTargetVerticalRotate::~ForkAlwaysTargetVerticalRotate() = default;

bool ForkAlwaysTargetVerticalRotate::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the target position is copied with a different store width.
void ForkAlwaysTargetVerticalRotate::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 speed = getActor()->getAngVelocity().length();
    mVFRValue.value = mVFRValue.prev_value = speed;
    mTargetPos = *mTargetPos_d;
    mFlags.set(Flag::Changeable);
}

void ForkAlwaysTargetVerticalRotate::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkAlwaysTargetVerticalRotate::loadParams_() {
    getStaticParam(&mRotSpdMax_s, "RotSpdMax");
    getStaticParam(&mRotSpdRatio_s, "RotSpdRatio");
    getStaticParam(&mIsUpdateTargetPos_s, "IsUpdateTargetPos");
    getStaticParam(&mIsIgnoreY_s, "IsIgnoreY");
    getStaticParam(&mOtherAxis_s, "OtherAxis");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the direction and cross product computations are scheduled in a different
// order. The arithmetic is identical.
void ForkAlwaysTargetVerticalRotate::calc_() {
    mVFRValue.lerp(*mRotSpdMax_s, *mRotSpdRatio_s, *mRotSpdMax_s * 0.1f, *mRotSpdMax_s * 0.03f);
    mVFRValue.updateStats();

    const sead::Vector3f* target = *mIsUpdateTargetPos_s ? mTargetPos_d : &mTargetPos;
    sead::Vector3f dir = *target - getActor()->getMtx().getTranslation();
    if (*mIsIgnoreY_s)
        dir.y = 0.0f;
    dir.normalize();

    sead::Vector3f ang = dir.cross(*mOtherAxis_s) * mVFRValue.value;
    static_cast<ksys::act::WeaponBase*>(getActor())->setAngularVelocity(ang);
}

}  // namespace uking::action
