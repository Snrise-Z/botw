#include "Game/Actor/Action/actionNavMeshMoveBase.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadScopedLock.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actOnGroundContact.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacterParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

NavMeshMoveBase::NavMeshMoveBase(const InitArg& arg) : ActionEx(arg) {}

void NavMeshMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
}

// NON_MATCHING: The compiler checks the sign of the saved speed before the finite-range test
// and reloads the floating-point limit instead of preserving it across the first lock.
void NavMeshMoveBase::leave_() {
    auto* nav = mActor->getNavMeshCharacter();
    if (!nav)
        return;

    const f32 speed = mSavedDesiredSpeed;
    if (!(sead::Mathf::abs(speed) > sead::Mathf::maxNumber() || speed < 0.0f ||
          sead::Mathf::isNan(speed))) {
        const auto lock = sead::makeScopedLock(nav->mCS);
        nav->mDesiredSpeed = speed;
        nav->mFlags.fetchOr(0x400);
    }

    const f32 limit = mSavedMaxSpeed;
    if (!(nav->mCharacter->mController->mMaxSpeed > limit)) {
        const f32 max_speed = sead::Mathf::abs(limit) > sead::Mathf::maxNumber() ?
                                  ksys::phys::NavMeshCharacterParam::cDefaultLimit :
                                  limit;
        const auto lock = sead::makeScopedLock(nav->mCS);
        nav->mMaxSpeed = max_speed;
        nav->mFlags.fetchOr(0x800);
    }
}

void NavMeshMoveBase::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mIsCheckCliff_s, "IsCheckCliff");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void NavMeshMoveBase::calc_() {
    updateMoveSpeed();
    updateRotation();
    if (isTargetInAttackRange())
        setFinished();
}

// NON_MATCHING: The target coordinates are loaded separately instead of in a pair and the
// horizontal direction components are assigned different registers across the range checks.
bool NavMeshMoveBase::isTargetInAttackRange() {
    auto* actor = mActor;
    const auto target = *getTargetPos();
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    auto dir = target - pos;
    const f32 distance = dir.length();
    dir.y = 0.0f;
    dir.normalize();

    const f32 range = *mFinRadius_s + act::getWeaponAttackRange(actor, *mWeaponIdx_s);
    if (distance <= range) {
        sead::Vector3f forward;
        actor->getMtx().getBase(forward, 2);
        if (dir.dot(forward) >= sead::Mathf::cos(*mFinRotate_s) &&
            act::checkNavMeshLineOfSightFromActorToTargetWithRadius(actor, &target, nullptr, range,
                                                                    3.0f))
            return true;
    }
    return false;
}

// NON_MATCHING: The horizontal velocity and both temporary chase speeds share a stack slot
// here. The original keeps a separate slot for the cliff speed and reuses the hit position
// for the turn speed, giving it a larger stack frame.
void NavMeshMoveBase::updateMoveSpeed() {
    auto* actor = mActor;
    auto* nav = actor->getNavMeshCharacter();
    if (!nav)
        return;

    sead::Vector3f forward;
    actor->getMtx().getBase(forward, 2);
    forward.normalize();
    nav->mCS.lock();
    auto dir = nav->getSearchDirection();
    nav->mCS.unlock();
    dir.y = 0.0f;
    f32 target_speed = dir.normalize() / 30.0f;
    if (sead::Mathf::equalsEpsilon(target_speed, 0.0f) && nav->getState() == 1) {
        nav->mCS.lock();
        dir.set(nav->getMoveDir());
        nav->mCS.unlock();
        dir.y = 0.0f;
        dir.normalize();
        target_speed = *mSpeed_s * 0.5f;
    }

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, forward, dir, sead::Vector3f::ey);

    bool use_normal_speed = true;
    sead::Vector3f hit;
    if (*mIsCheckCliff_s) {
        auto velocity = actor->getVelocity();
        velocity.y = 0.0f;
        velocity.normalize();
        const bool clear =
            !act::checkNavMeshLineOfSightAlongDir(3.5f, actor, velocity, &hit, 1, nullptr) ||
            forward.dot(dir) >= 0.9848077f;
        const bool blocked = act::hasSteepContact(actor, false) &&
                             velocity.dot(act::getSteepContact(actor, 0)->separatingNormal) < 0.0f;
        use_normal_speed = clear || blocked;
    }

    if (use_normal_speed) {
        if (angle > 2.0f * *mRotSpd_s)
            mMoveSpeed.chase(*mSpeed_s * 0.5f, *mSpeed_s * 0.05f);
        else
            mMoveSpeed.chase(target_speed, *mSpeed_s * *mAccRatio_s);
        mCliffTimer.reset(6.0f);
    } else {
        if (!hit.isNan()) {
            const auto pos = actor->getMtx().getTranslation();
            const sead::Vector2f delta(hit.x - pos.x, hit.z - pos.z);
            const f32 speed = delta.length() * 0.1f;
            mMoveSpeed.chase(speed, 1.0f);
        }
        mCliffTimer.update();
    }
    mMoveSpeed.setToMin(*mSpeed_s);
    mMoveSpeed.updateStats();
    auto* cc = actor->getCharacterController();
    applyMoveVelocity(cc, forward, mMoveSpeed.value);
}

// NON_MATCHING: Negated gravity is spilled to a separate temporary before normalization rather
// than using the gravity output for the up vector. The projection and turn use the same axes.
void NavMeshMoveBase::updateRotation() {
    auto* actor = mActor;
    auto* nav = actor->getNavMeshCharacter();
    if (!nav)
        return;

    act::getActorRotationMatrix2(&mRotationMtx, actor);
    nav->mCS.lock();
    auto dir = nav->getSearchDirection();
    nav->mCS.unlock();
    if (sead::Mathf::equalsEpsilon(dir.x, 0.0f) && sead::Mathf::equalsEpsilon(dir.z, 0.0f) &&
        nav->getState() == 1) {
        nav->mCS.lock();
        dir.set(nav->getMoveDir());
        nav->mCS.unlock();
    }

    sead::Vector3f gravity;
    act::getActorGravity(&gravity, actor);
    auto up = -gravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();
    act::rotateMatrixTowardsDir2(&mRotationMtx, dir, up, true, 0.25f, *mRotSpd_s,
                                 *mRotSpd_s * 0.1f);
    const sead::Matrix34f mtx(mRotationMtx);
    setRotationMtx(mtx);
}

void NavMeshMoveBase::setRotationMtx(const sead::Matrix34f& mtx) {
    if (auto* cc = mActor->getCharacterController())
        cc->setMtxForRotation(mtx);
}

void NavMeshMoveBase::applyMoveVelocity(ksys::phys::CharacterController* cc,
                                        const sead::Vector3f& dir, f32 speed) {
    if (!cc)
        return;
    cc->setSpeed(speed * 30.0f);
    act::setCharacterControllerFrontDir(cc, dir);
}

sead::Vector3f* NavMeshMoveBase::getTargetPos() {
    return mTargetPos_d;
}

f32 NavMeshMoveBase::getSpeed() const {
    return *mSpeed_s;
}

f32 NavMeshMoveBase::getRotSpd() const {
    return *mRotSpd_s;
}

}  // namespace uking::action
