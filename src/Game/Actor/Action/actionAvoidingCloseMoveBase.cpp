#include "Game/Actor/Action/actionAvoidingCloseMoveBase.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actOnGroundContact.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

// NON_MATCHING: the compiler splits the rotation speed and blocked timer initialization
// into two stores and schedules the first parameter pointer store later.
AvoidingCloseMoveBase::AvoidingCloseMoveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AvoidingCloseMoveBase::~AvoidingCloseMoveBase() = default;

bool AvoidingCloseMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AvoidingCloseMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mAvoidanceOffset.set(0.0f, 0.0f, 0.0f);
    act::getActorRotationMatrix2(&mRotationMtx, actor);
    const f32 speed = actor->getAngVelocity().length();
    mRotationSpeed = speed > *mRotSpd_s ? *mRotSpd_s : speed;
    mBlockedTimer.reset(6.0f);
    mFlags.set(Flag::Changeable);
}

void AvoidingCloseMoveBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void AvoidingCloseMoveBase::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void AvoidingCloseMoveBase::calc_() {
    ksys::act::ai::Action::calc_();
}

ksys::act::AwarenessSource* AvoidingCloseMoveBase::getNearbyActor(s32 index) const {
    return nullptr;
}

bool AvoidingCloseMoveBase::isIgnoredNearbyActor(ksys::act::AwarenessSource* source) const {
    return false;
}

f32 AvoidingCloseMoveBase::getSpeed() const {
    return *mSpeed_s;
}

void AvoidingCloseMoveBase::applyRotationToCharacterController(sead::Matrix34f* mtx) {
    if (auto* cc = mActor->getCharacterController())
        cc->setMtxForRotation(*mtx);
}

// NON_MATCHING: gravity and the up vector use different stack slots, and the compiler computes
// the random side as a word instead of sign-extending a byte. Both yield -1 or 1 from bit one.
void AvoidingCloseMoveBase::calcAvoidNearbyActorsOffset(sead::Vector3f* offset) {
    auto* actor = mActor;
    const auto pos = actor->getMtx().getTranslation();
    sead::Vector3f target_dir = *mTargetPos_d;
    target_dir -= pos;
    target_dir.y = 0.0f;
    target_dir.normalize();

    sead::Vector3f gravity;
    act::getActorGravity(&gravity, actor);
    gravity *= 1.0f / 900.0f;
    sead::Vector3f up = -gravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    for (s32 i = 0; i < 10; ++i) {
        auto* source = getNearbyActor(i);
        if (!source)
            break;
        if (isIgnoredNearbyActor(source))
            continue;

        const auto other_pos = source->getMtx().getTranslation();
        sead::Vector3f dir = other_pos - pos;
        if (sead::Mathf::abs(dir.y) >= 3.0f)
            continue;
        ksys::util::projectOnPlane(&dir, dir, up);
        const f32 distance = dir.normalize();
        if (distance > 10.0f)
            break;
        if ((other_pos - *mTargetPos_d).length() < sead::Mathf::epsilon())
            continue;

        if (target_dir.dot(dir) >= sead::Mathf::cos(sead::Mathf::deg2rad(120.0f))) {
            const f32 weight = distance > sead::Mathf::epsilon() ? 1.25f / distance : 10.0f;
            *offset -= dir * sead::Mathf::clamp(weight, 0.0f, 10.0f);
        }
    }

    sead::Vector3f along = *offset;
    ksys::util::projectOnNormal(&along, along, target_dir);
    const f32 length = along.length();
    if (length > 4.0f && along.dot(target_dir) < 0.0f) {
        const f32 horizontal = sead::Mathf::sqrt(offset->x * offset->x + offset->z * offset->z);
        if (horizontal < sead::Mathf::epsilon()) {
            const s32 side = s32(sead::GlobalRandom::instance()->getU32() & 2) - 1;
            const f32 shift = side * 0.7f;
            offset->x = shift;
            offset->z = shift;
        } else if (horizontal < 1.0f) {
            offset->x /= horizontal;
            offset->z /= horizontal;
        } else {
            offset->x *= length;
            offset->z *= length;
        }
    }

    const f32 limit = *mSpeed_s * 2.0f;
    if (offset->length() > limit) {
        const f32 distance = offset->length();
        if (distance > 0.0f)
            *offset *= limit / distance;
    }
    ksys::util::projectOnPlane(offset, *offset, target_dir);
}

// NON_MATCHING: the compiler loads the Z velocity directly as a float and pairs the X store
// with the zero Y component rather than pairing Y with Z.
s32 AvoidingCloseMoveBase::checkNavMeshAhead(f32 speed) {
    auto* actor = mActor;
    if (!actor)
        return 1;

    const auto& speed_vector = actor->getVelocity();
    sead::Vector3f velocity(speed_vector.x, 0.0f, speed_vector.z);
    velocity.normalize();
    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    front.normalize();
    if (front.dot(velocity) >= sead::Mathf::cos(sead::Mathf::deg2rad(15.0f))) {
        bool reached = false;
        const f32 distance = sead::Mathf::min(speed, 2.0f);
        if (act::checkNavMeshLineOfSightAlongDir(distance, actor, velocity, nullptr, 0, &reached))
            return 0;
        return reached ? 2 : 1;
    }
    return 1;
}

bool AvoidingCloseMoveBase::isFacingUphill() {
    auto* actor = mActor;
    if (!actor)
        return false;

    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    front.normalize();
    if (!act::hasSteepContact(actor, false))
        return false;
    return front.dot(act::getSteepContact(actor, 0)->separatingNormal) < 0.0f;
}

}  // namespace uking::action
