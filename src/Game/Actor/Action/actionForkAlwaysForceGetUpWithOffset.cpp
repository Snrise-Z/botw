#include "Game/Actor/Action/actionForkAlwaysForceGetUpWithOffset.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

ForkAlwaysForceGetUpWithOffset::ForkAlwaysForceGetUpWithOffset(const InitArg& arg)
    : ForkAlwaysForceGetUp(arg) {}

ForkAlwaysForceGetUpWithOffset::~ForkAlwaysForceGetUpWithOffset() = default;

bool ForkAlwaysForceGetUpWithOffset::init_(sead::Heap* heap) {
    return ForkAlwaysForceGetUp::init_(heap);
}

void ForkAlwaysForceGetUpWithOffset::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAlwaysForceGetUp::enter_(params);
}

void ForkAlwaysForceGetUpWithOffset::leave_() {
    ForkAlwaysForceGetUp::leave_();
}

void ForkAlwaysForceGetUpWithOffset::loadParams_() {
    ForkAlwaysForceGetUp::loadParams_();
    getStaticParam(&mRotCenterPos_s, "RotCenterPos");
}

// NON_MATCHING: the two rotation products are computed in a different order and the rotation
// centre is reloaded for the second product instead of being kept. The arithmetic is identical.
void ForkAlwaysForceGetUpWithOffset::calc_() {
    ForkAlwaysForceGetUp::calc_();

    if (mIsRotDone)
        return;

    auto* cc = getActor()->getCharacterController();
    if (!cc)
        return;

    // The offset direction is the difference between the actor's rotation and the rotation
    // applied by this action, both applied to the rotation centre.
    const sead::Vector3f& rot_center = *mRotCenterPos_s;
    sead::Vector3f dir = rot_center;
    dir.rotate(getActor()->getMtx());
    sead::Vector3f action_dir = rot_center;
    action_dir.rotate(mRotMtx);
    dir -= action_dir;

    if (cc->getState() != 3)
        dir.y += getActor()->getVelocity().y;

    uking::act::setCharacterControllerFrameVelocity(cc, dir);
}

}  // namespace uking::action
