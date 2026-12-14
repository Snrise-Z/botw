#include "Game/Actor/Action/actionReloadArrow.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

// NON_MATCHING: the vtable store and the zero-initialisation of the pointer members are
// scheduled in a different order; the vtable and the values are identical.
ReloadArrow::ReloadArrow(const InitArg& arg) : ActionEx(arg) {}

ReloadArrow::~ReloadArrow() = default;

void ReloadArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);

    playAS("ArrowReload", false, 0, 0, -1.0f);

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    {
        uking::act::Weapon::ActionRequest request;
        request.action = 3;
        uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
    }

    const sead::Vector3f velocity = mActor->getVelocity();
    mSpeedVFR.value = mSpeedVFR.prev_value = velocity.length();

    sead::Vector3f ang_vel{0.0f, 0.0f, 0.0f};
    ang_vel.y = mActor->getAngVelocity().y;
    mTurnAngularVelocity = ang_vel.length();
    mAngularVelocityVFR.value = ang_vel;
    mAngularVelocityVFR.prev_value = ang_vel;
}

void ReloadArrow::leave_() {
    ActionEx::leave_();

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    {
        uking::act::Weapon::ActionRequest request;
        request.action = 5;
        uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
    }
}

void ReloadArrow::loadParams_() {
    if (!mActor->getParam())
        return;

    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ReloadArrow::calc_() {
    mSpeedVFR *= *mStopSpeedRatio_s;
    mSpeedVFR.updateStats();

    if (auto* cc = mActor->getCharacterController()) {
        const sead::Matrix34f& mtx = mActor->getMtx();
        const sead::Vector3f front_dir{mtx(0, 2), mtx(1, 2), mtx(2, 2)};
        uking::act::setCharacterControllerFrontDir(cc, front_dir);
        cc->setSpeed(mSpeedVFR.value * 30.0f);
    }

    updateTurnAngularVelocity();

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    {
        uking::act::Weapon::ActionRequest request;
        request.action = 3;
        uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
    }

    if (isFinishedAS(0, 0))
        setFinished();
}

// NON_MATCHING: register allocation, instruction scheduling and local stack slot assignment
// differ (the compiler keeps the actor in a callee-saved register, orders the position and
// direction loads differently and uses a smaller frame); the logic and the computed values are
// identical.
void ReloadArrow::updateTurnAngularVelocity() {
    const sead::Matrix34f& mtx = mActor->getMtx();
    sead::Vector3f target_dir = *mTargetPos_d;
    target_dir.y = 0.0f;
    target_dir.x -= mtx(0, 3);
    target_dir.z -= mtx(2, 3);
    target_dir.normalize();

    sead::Vector3f axis;
    f32 angle;
    const sead::Vector3f front_dir{mtx(0, 2), mtx(1, 2), mtx(2, 2)};
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, target_dir, sead::Vector3f::ey);

    const f32 rot_speed = *mRotSpeed_s;
    ksys::VFR::lerp(&mTurnAngularVelocity, angle, 0.15f, rot_speed, 0.017453292f);
    mTurnAngularVelocity = sead::Mathf::clamp(mTurnAngularVelocity, -rot_speed, rot_speed);

    mAngularVelocityVFR.chase(axis * mTurnAngularVelocity, rot_speed);
    mAngularVelocityVFR.updateStats();

    if (auto* cc = mActor->getCharacterController())
        cc->setAngularVelocity(mAngularVelocityVFR.value * 30.0f);
}

bool ReloadArrow::isChangeable() const {
    return false;
}

}  // namespace uking::action
