#include "Game/Actor/Action/actionForkAlwaysRotate.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

ForkAlwaysRotate::ForkAlwaysRotate(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkAlwaysRotate::~ForkAlwaysRotate() = default;

bool ForkAlwaysRotate::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAlwaysRotate::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 speed = getActor()->getAngVelocity().length();
    mVFRValue.value = speed;
    mVFRValue.prev_value = speed;
    mFlags.set(Flag::Changeable);
}

void ForkAlwaysRotate::leave_() {
    if (*mOnEndForceStop_s)
        static_cast<ksys::act::WeaponBase*>(getActor())
            ->setAngularVelocity(const_cast<sead::Vector3f&>(sead::Vector3f::zero));
}

void ForkAlwaysRotate::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mOnEndForceStop_s, "OnEndForceStop");
    getStaticParam(&mRotAxis_s, "RotAxis");
}

// NON_MATCHING: the actor pointer is evaluated after the velocity components are stored
// instead of before. The computation is identical.
void ForkAlwaysRotate::calc_() {
    const f32 max_speed = sead::Mathf::max(*mRotSpd_s, mVFRValue.value);
    mVFRValue.lerp(*mRotSpd_s, 0.12f, max_speed * 0.2f, max_speed * 0.05f);
    mVFRValue.updateStats();

    sead::Vector3f ang = *mRotAxis_s * mVFRValue.value;
    static_cast<ksys::act::WeaponBase*>(getActor())->setAngularVelocity(ang);
}

}  // namespace uking::action
