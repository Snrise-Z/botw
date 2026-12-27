#include "Game/Actor/Action/actionWaterFloatBase.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

WaterFloatBase::WaterFloatBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool WaterFloatBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaterFloatBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    mCCAccessor.changeMotionType(cc, ksys::act::MotionType::Hover);
    mFloatSpeedY = mActor->getVelocity().y * 30.0f;
}

void WaterFloatBase::calc_() {
    updateFloatVerticalVelocity();
}

inline void WaterFloatBase::adjustFloatSpeed(ksys::phys::CharacterController* cc,
                                             f32* speed) const {
    f32 depth = 0.0f;
    if (mActor->getInWater()) {
        const f32 pos_y = mActor->getMtx().getTranslation().y;
        depth = mActor->getWaterSurfaceY() - pos_y;
    }

    ai::calcFloatVerticalSpeed(*speed, depth, *mFloatDepth_s, *mInWaterDepth_s, *mFloatRadius_s,
                               *mFloatCycleTime_s, *mChangeDepthSpeed_s, speed);
    if (*mIsCheckWaterFall_s && cc->mFlags1.isOnBit(4))
        *speed = 0.0f;
}

void WaterFloatBase::updateFloatVerticalVelocity() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    auto velocity = cc->getVelocity() * (1.0f / 30.0f);
    adjustFloatSpeed(cc, &velocity.y);
    act::setCharacterControllerFrameVelocity(cc, velocity);
    mFloatSpeedY = velocity.y * 30.0f;
}

void WaterFloatBase::calcFloatSpeedY() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    f32 speed = cc->getVelocity().y / 30.0f;
    adjustFloatSpeed(cc, &speed);
    mFloatSpeedY = speed * 30.0f;
}

void WaterFloatBase::leave_() {
    auto* actor = mActor;
    mCCAccessor.resetRigidBodyMotion(actor);
    mCCAccessor.resetMotionType(actor->getCharacterController());
}

void WaterFloatBase::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
    getStaticParam(&mIsCheckWaterFall_s, "IsCheckWaterFall");
}

}  // namespace uking::action
