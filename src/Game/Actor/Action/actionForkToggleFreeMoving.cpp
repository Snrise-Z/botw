#include "Game/Actor/Action/actionForkToggleFreeMoving.h"

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"

namespace uking::action {

/// The name of the physics body group whose rigid bodies have their gravity toggled. The original
/// uses a static string of its own here instead of ksys::act::getStr_Body().
static sead::SafeString sBodyName = "Body";

ForkToggleFreeMoving::ForkToggleFreeMoving(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkToggleFreeMoving::~ForkToggleFreeMoving() = default;

bool ForkToggleFreeMoving::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkToggleFreeMoving::enter_(ksys::act::ai::InlineParamPack* params) {
    switch (*mEnterChoice_s) {
    case 1:
        setFreeMoving(true);
        break;
    case 2:
        setFreeMoving(false);
        break;
    default:
        break;
    }

    mFlags.set(Flag::Changeable);
}

void ForkToggleFreeMoving::leave_() {
    switch (*mLeaveChoice_s) {
    case 1:
        setFreeMoving(true);
        break;
    case 2:
        setFreeMoving(false);
        break;
    default:
        break;
    }
}

void ForkToggleFreeMoving::loadParams_() {
    getStaticParam(&mEnterChoice_s, "EnterChoice");
    getStaticParam(&mLeaveChoice_s, "LeaveChoice");
}

void ForkToggleFreeMoving::calc_() {
    ksys::act::ai::Action::calc_();
}

void ForkToggleFreeMoving::setFreeMoving(bool enabled) {
    const f32 gravity_factor = enabled ? 0.0f : 1.0f;

    if (auto* body_set = mActor->getRigidBodyByName(sBodyName.cstr())) {
        const auto& bodies = body_set->getRigidBodies();
        const s32 num_bodies = bodies.size();
        for (s32 i = 0; i < num_bodies; ++i)
            bodies[i]->setGravityFactor(gravity_factor);
    }

    if (auto* controller = mActor->getCharacterController()) {
        controller->setMotionType(enabled ? ksys::act::MotionType::Hover :
                                            ksys::act::MotionType::Normal);
        controller->setGravityFactor(gravity_factor);
    }
}

}  // namespace uking::action
