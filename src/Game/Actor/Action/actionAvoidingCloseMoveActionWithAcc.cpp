#include "Game/Actor/Action/actionAvoidingCloseMoveActionWithAcc.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

AvoidingCloseMoveActionWithAcc::AvoidingCloseMoveActionWithAcc(const InitArg& arg)
    : AvoidingCloseMoveBase(arg) {}

AvoidingCloseMoveActionWithAcc::~AvoidingCloseMoveActionWithAcc() = default;

bool AvoidingCloseMoveActionWithAcc::init_(sead::Heap* heap) {
    return AvoidingCloseMoveBase::init_(heap);
}

void AvoidingCloseMoveActionWithAcc::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidingCloseMoveBase::enter_(params);
}

void AvoidingCloseMoveActionWithAcc::leave_() {
    AvoidingCloseMoveBase::leave_();
}

void AvoidingCloseMoveActionWithAcc::loadParams_() {
    AvoidingCloseMoveBase::loadParams_();
    getStaticParam(&mAccRatio_s, "AccRatio");
}

// Turns the character controller towards @a dir while moving it. The actor keeps moving in the
// direction it faces, slowed down while it has to turn by more than a quarter turn per frame; when
// it has to turn by more than a right angle it only turns towards its target without moving.
// NON_MATCHING: the forward direction is loaded with its last component straight into a float
// register and the turn angle is reloaded from its stack slot instead of being kept in a
// callee-saved register; every value, call and branch is identical.
bool AvoidingCloseMoveActionWithAcc::moveCharacterController(f32 target_dist,
                                                             ksys::phys::CharacterController* cc,
                                                             const sead::Vector3f& dir) {
    auto* actor = mActor;
    sead::Vector3f move_dir = dir * getSpeed();

    sead::Vector3f forward = actor->getMtx().getBase(2);
    forward.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, forward, dir, sead::Vector3f::ey);

    if (angle >= sead::Mathf::pi() * 0.5f) {
        move_dir = sead::Vector3f::zero;
    } else {
        const f32 rot_spd = *mRotSpd_s * 2.5f;
        const f32 speed = getSpeed();
        if (angle > rot_spd)
            move_dir = forward * (speed * 0.5f);
        else
            move_dir = forward * speed;
    }

    uking::ai::turnCharacterControllerTowardDir(cc, actor, &move_dir, *mAccRatio_s);
    return true;
}

void AvoidingCloseMoveActionWithAcc::calc_() {
    AvoidingCloseMoveBase::calc_();
}

}  // namespace uking::action
