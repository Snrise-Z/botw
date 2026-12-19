#include "Game/Actor/Action/actionCatch.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

namespace {

/// Resets @a value to @a v, clearing its statistics.
void resetVFRValue(ksys::VFRValue& value, f32 v) {
    value.value = v;
    value.prev_value = v;
}

/// Returns the direction opposite to the controller's gravity, i.e. "up".
sead::Vector3f getUpDir(const ksys::phys::CharacterController* cc) {
    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

}  // namespace

Catch::Catch(const InitArg& arg) : ActionEx(arg) {}

Catch::~Catch() = default;

void Catch::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetWeapon_d, &accessor);
    mActor->getASList()->goLimpFromHeadShotMaybe(0x2c, accessor.getProfile(), 0);

    const sead::Vector3f up = getUpDir(cc);

    playASName();

    // Face the direction the actor was moving in.
    sead::Vector3f front_dir = mActor->getVelocity();
    ksys::util::projectOnPlane(&front_dir, front_dir, up);
    const f32 speed = front_dir.normalize();
    resetVFRValue(mMoveSpeed, speed);
    uking::act::setCharacterControllerFrontDir(cc, front_dir);

    resetVFRValue(mRotSpd, mActor->getAngVelocity().length());

    uking::act::getActorRotationMatrix2(&mRotationMtx, mActor);

    mIsCaught = false;
    mIsEquipped = false;
}

void Catch::leave_() {
    ActionEx::leave_();
}

void Catch::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetWeapon_d, "TargetWeapon");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mASName_s, "ASName");
}

// NON_MATCHING: the two adjacent float stores that reset the rotation speed are emitted as two
// separate stores instead of one paired store; the stored values and all calls are identical.
void Catch::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    mMoveSpeed *= 0.65f;
    mMoveSpeed.updateStats();
    cc->setSpeed(mMoveSpeed.value * 30.0f);

    auto* target = sead::DynamicCast<ksys::act::Actor>(mTargetWeapon_d->getProc(nullptr, nullptr));
    if (!target) {
        uking::act::dampCharacterControllerAngularVelocity(cc, 0.65f);
    } else if (mIsCaught) {
        uking::act::dampCharacterControllerAngularVelocity(cc, 0.8f);
    } else {
        uking::act::getActorRotationMatrix2(&mRotationMtx, mActor);

        const sead::Vector3f up = getUpDir(cc);

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetWeapon_d, &accessor);

        // Turn towards the weapon; only its position on the plane perpendicular to the up
        // direction matters.
        sead::Vector3f dir =
            accessor.getActorMtx().getTranslation() - mActor->getMtx().getTranslation();
        ksys::util::projectOnPlane(&dir, dir, up);
        dir.normalize();

        mRotSpd.lerp(*mRotSpd_s, 0.12f);
        mRotSpd.updateStats();
        uking::act::rotateMatrixTowardsDir2(&mRotationMtx, dir, up, true, 0.12f, mRotSpd.value,
                                            mRotSpd.value * 0.1f);
        uking::act::setCharacterControllerRotationMatrix2(&mRotationMtx, cc);

        auto* as_list = mActor->getASList();
        if (!as_list) {
            setFailed();
        } else if (as_list->invokeSequenceCallback(0x45, nullptr, 0, 0,
                                                   &ksys::as::getASEventForFirstSlot, 0, true)) {
            // The animation reached the frame where the actor actually grabs the weapon.
            if (target->isSleep()) {
                mIsEquipped = false;
            } else if (auto* weapon = sead::DynamicCast<uking::act::Weapon>(target)) {
                if (uking::ai::isCatchTargetUncatchable(mTargetWeapon_d, 1000.0f, 1000.0f,
                                                        sead::Mathf::pi(), mActor)) {
                    mIsEquipped = false;
                } else if (target->getActorFlags2().isOn(
                               ksys::act::Actor::ActorFlag2::IsGearMgrTarget)) {
                    mIsEquipped = false;
                } else {
                    mIsEquipped = uking::ai::equipWeaponActor(mActor, weapon, *mWeaponIdx_s);
                }
            } else {
                mIsEquipped = false;
            }

            resetVFRValue(mRotSpd, mActor->getAngVelocity().length());
            mIsCaught = true;
        }
    }

    if (isFinishedAS(0, 0)) {
        if (mIsEquipped)
            setFinished();
        else
            setFailed();
    }
}

void Catch::playASName() {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

}  // namespace uking::action
