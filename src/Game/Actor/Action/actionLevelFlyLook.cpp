#include "Game/Actor/Action/actionLevelFlyLook.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

LevelFlyLook::LevelFlyLook(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LevelFlyLook::~LevelFlyLook() = default;

bool LevelFlyLook::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LevelFlyLook::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    cc->setMotionType(ksys::act::MotionType::Hover);
    auto* actor = mActor;
    mVerticalSpeed = actor->getVelocity().y;
    mRotationSpeed = actor->getAngVelocity().y;
    act::getActorRotationMatrix2(&mRotation, actor);
    actor->getMtx().getTranslation(mStartPos);
    mStuckTimer.reset(8.0f);
    mLastHeight = mStartPos.y;
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void LevelFlyLook::leave_() {
    ksys::act::ai::Action::leave_();
}

void LevelFlyLook::loadParams_() {
    getStaticParam(&mHeight_s, "Height");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: Different spills for the target and up vectors; the final squared Z term is added
// on the right.
void LevelFlyLook::calc_() {
    auto* actor = mActor;
    const auto pos = actor->getMtx().getTranslation();
    if (isTargetHeightReached(pos.y)) {
        setFinished();
        return;
    }

    const f32 delta = pos.y - mLastHeight;
    if (delta <= 0.001f && delta >= -0.001f) {
        if (mStuckTimer.value <= sead::Mathf::epsilon()) {
            setFailed();
            return;
        }
        mStuckTimer.update();
    } else {
        mLastHeight = pos.y;
        mStuckTimer.value = 8.0f;
        mStuckTimer.previous_value = 8.0f;
    }

    const f32& speed = *mSpeed_s;
    const f32 speed_step = speed * 0.1f * ksys::VFR::instance()->getDeltaFrame();
    sead::Mathf::chase(&mVerticalSpeed, speed, speed_step);
    const f32& rot_speed = *mRotSpeed_s;
    const f32 rot_step = rot_speed * *mRotRatio_s * ksys::VFR::instance()->getDeltaFrame();
    sead::Mathf::chase(&mRotationSpeed, rot_speed, rot_step);

    auto* cc = actor->getCharacterController();
    if (!cc)
        return;

    sead::Vector3f velocity;
    cc->getLinearVelocity(&velocity);
    if (sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z) > 0.0f)
        act::dampCharacterControllerVelocityExceptAlongDir(cc, cc->mGravityDir, *mPosReduceRatio_s);

    auto dir = *mTargetPos_d - pos;
    dir.normalize();
    auto up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up.set(0.0f, 1.0f, 0.0f);
    up.normalize();
    auto vertical = up * mVerticalSpeed;
    if (getTargetHeight() < pos.y)
        vertical = -vertical;

    cc->getLinearVelocity(&velocity);
    velocity *= 1.0f / 30.0f;
    sead::Vector3f horizontal;
    ksys::util::projectOnPlane(&horizontal, velocity, up);
    act::setCharacterControllerFrameVelocity(cc, vertical + horizontal);
    act::getActorRotationMatrix2(&mRotation, actor);
    act::rotateMtx33TowardsDirAtSpeed2(&mRotation, dir, up, true, mRotationSpeed);
    act::setCharacterControllerRotationMatrix2(&mRotation, cc);
}

f32 LevelFlyLook::getTargetHeight() {
    return mStartPos.y + *mHeight_s;
}

bool LevelFlyLook::isTargetHeightReached(f32 height) {
    return false;
}

}  // namespace uking::action
