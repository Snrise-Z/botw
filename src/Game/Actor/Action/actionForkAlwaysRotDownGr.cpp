#include "Game/Actor/Action/actionForkAlwaysRotDownGr.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

ForkAlwaysRotDownGr::ForkAlwaysRotDownGr(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkAlwaysRotDownGr::~ForkAlwaysRotDownGr() = default;

bool ForkAlwaysRotDownGr::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the sign constants are materialised in the opposite order and the timer reset
// and flag update are ordered differently. The result is identical.
void ForkAlwaysRotDownGr::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = getActor()->getCharacterController();

    const f32 sign = getActor()->getMtx().m[1][2] < 0.0f ? -1.0f : 1.0f;
    mRotAxis.set(sign, 0.0f, 0.0f);

    if (cc) {
        cc->mFlags2.setBit(1);
        cc->mFrameVelocity = mRotAxis;
    }

    mSkipFirstCalc = true;
    mFlags.set(Flag::Changeable);
    mVFRValue.value = 0.0f;
    mVFRValue.prev_value = 0.0f;
}

void ForkAlwaysRotDownGr::leave_() {
    if (auto* cc = getActor()->getCharacterController())
        cc->mFlags2.resetBit(1);
}

void ForkAlwaysRotDownGr::loadParams_() {
    getStaticParam(&mGroundRotAngle_s, "GroundRotAngle");
}

// NON_MATCHING: the actor pointer is evaluated after the velocity components are stored
// instead of before. The computation is identical.
void ForkAlwaysRotDownGr::calc_() {
    auto* cc = getActor()->getCharacterController();
    if (!cc)
        return;

    if (cc->isTouchingGround()) {
        uking::act::reduceAngularVelocityByRatio(getActor(), 0.01f);
        return;
    }

    if (mSkipFirstCalc) {
        mSkipFirstCalc = false;
        return;
    }

    mVFRValue.lerp(*mGroundRotAngle_s, 0.06f);
    mVFRValue.setToMin(*mGroundRotAngle_s);

    sead::Vector3f axis = mRotAxis;
    axis.rotate(getActor()->getMtx());
    mVFRValue.updateStats();

    sead::Vector3f ang = axis * mVFRValue.value;
    static_cast<ksys::act::WeaponBase*>(getActor())->setAngularVelocity(ang);
}

}  // namespace uking::action
