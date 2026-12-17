#include "Game/Actor/Action/actionFreeMoveToNearGround.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::action {

FreeMoveToNearGround::FreeMoveToNearGround(const InitArg& arg) : FreeMoveToTarget(arg) {}

// The empty asm barrier keeps the body from being discarded as an empty one; with it the
// destructor stores this class's vtable pointer before chaining to the base destructor, like the
// original does.
FreeMoveToNearGround::~FreeMoveToNearGround() {
    asm("");
}

bool FreeMoveToNearGround::init_(sead::Heap* heap) {
    return FreeMoveToTarget::init_(heap);
}

// NON_MATCHING: the compiler groups the constant stores that reset the timer and initialise the
// speed scale into wider stores differently; the same stores are emitted otherwise. Codegen only.
void FreeMoveToNearGround::enter_(ksys::act::ai::InlineParamPack* params) {
    mMoveSpeed = 0.0f;
    FreeMoveToTarget::enter_(params);
    mTimer.reset(45.0f);
    mSpeedScale.value = 1.0f;
    mSpeedScale.prev_value = 1.0f;
}

void FreeMoveToNearGround::leave_() {
    FreeMoveToTarget::leave_();
}

void FreeMoveToNearGround::loadParams_() {
    FreeMoveToTarget::loadParams_();
    getStaticParam(&mReduceSpeedRateWithWind_s, "ReduceSpeedRateWithWind");
    getStaticParam(&mWindVelocityLimit4Reduce_s, "WindVelocityLimit4Reduce");
}

void FreeMoveToNearGround::calc_() {
    FreeMoveToTarget::calc_();

    sead::Vector3f dir;
    if (!getGroundContactDir(&dir)) {
        mTimer.reset(45.0f);
        return;
    }

    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon()) {
        setFailed();
        return;
    }

    if (mTimer.value < 30.0f)
        mDirection = dir;
}

// NON_MATCHING: the body position temporary and the form radius temporary are kept in two separate
// stack slots instead of sharing one, which also reorders the loads of the difference vector's
// components and picks different callee-saved float registers for them. Codegen only.
bool FreeMoveToNearGround::getGroundContactDir(sead::Vector3f* out) {
    auto* cc = getActor()->getCharacterController();
    if (!cc)
        return false;

    auto* contact_points = cc->getContactPointInfo();
    if (!contact_points)
        return false;

    auto it = contact_points->begin();
    const auto end = contact_points->end();
    for (; it != end; ++it) {
        sead::Vector3f body_pos;
        cc->getCurrentRigidBodyPosition(&body_pos);
        const sead::Vector3f point_pos =
            it.getPointPosition(ksys::phys::ContactPointInfo::Iterator::Point::BodyA);

        sead::Vector3f diff = body_pos - point_pos;

        // The original stores the result of the radius query in the radius itself, so the float
        // only ever holds 1.0 or 0.0 and is never read again; the check below uses zero instead.
        f32 form_radius;
        form_radius = cc->getFormRadius(&form_radius, 0);

        const f32 distance = diff.normalize();
        if (distance <= 0.0f) {
            if (out)
                *out = cc->mVelocity;
            return true;
        }

        if (diff.dot(cc->mVelocity) < 0.0f) {
            if (out)
                *out = diff;
            return true;
        }
    }

    return false;
}

bool FreeMoveToNearGround::initMove(ksys::phys::CharacterController* cc) {
    if (!cc)
        return false;

    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    mDirection = *mTargetPos_d - actor_pos;
    const f32 distance = mDirection.normalize();
    if (distance <= *mFinishRadius_s)
        mDirection = cc->mVelocity;

    mMoveSpeed = *mSpeed_s * sead::GlobalRandom::instance()->getF32Range(0.7f, 1.3f);
    setMoveSpeedMaybe(cc->getSpeed());
    return true;
}

f32 FreeMoveToNearGround::getMoveSpeed() {
    return mMoveSpeed;
}

void FreeMoveToNearGround::updateMoveSpeed(f32 move_speed, ksys::phys::CharacterController* cc) {
    FreeMove::updateMoveSpeed(move_speed, cc);

    if (!cc)
        return;

    if (*mReduceSpeedRateWithWind_s < 1.0f) {
        auto* chemical = getActor()->getChemicalStuff();
        if (!chemical)
            return;

        const f32 wind_limit =
            *mWindVelocityLimit4Reduce_s > 0.0f ? *mWindVelocityLimit4Reduce_s : 0.01f;

        // Bit 24 of the chemical's flags keeps the stored wind velocity from being used.
        const sead::Vector3f& wind_velocity =
            (chemical->mFlags & (1u << 24)) ? sead::Vector3f::zero : chemical->mWindVelocity;
        const f32 wind_rate =
            sead::Mathf::clamp(wind_velocity.length(), 0.0f, wind_limit) / wind_limit;

        mSpeedScale.lerp(wind_rate * (*mReduceSpeedRateWithWind_s - 1.0f) + 1.0f, 0.22f);
        cc->setSpeed(mSpeed.value * mSpeedScale.value);
    }
}

}  // namespace uking::action
