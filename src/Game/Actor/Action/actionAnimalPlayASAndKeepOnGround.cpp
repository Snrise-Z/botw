#include "Game/Actor/Action/actionAnimalPlayASAndKeepOnGround.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

AnimalPlayASAndKeepOnGround::AnimalPlayASAndKeepOnGround(const InitArg& arg)
    : PlayASForAnimalUnit(arg) {}

AnimalPlayASAndKeepOnGround::~AnimalPlayASAndKeepOnGround() = default;

bool AnimalPlayASAndKeepOnGround::init_(sead::Heap* heap) {
    return PlayASForAnimalUnit::init_(heap);
}

void AnimalPlayASAndKeepOnGround::enter_(ksys::act::ai::InlineParamPack* params) {
    *mIsChangeableStateFreeFall_a = false;
    PlayASForAnimalUnit::enter_(params);
    mDownImpulseTimer.reset(15.0f);
}

void AnimalPlayASAndKeepOnGround::leave_() {
    *mIsChangeableStateFreeFall_a = true;
    PlayASForAnimalUnit::leave_();
}

void AnimalPlayASAndKeepOnGround::loadParams_() {
    PlayASForAnimalUnit::loadParams_();
    getStaticParam(&mDownImpulseScale_s, "DownImpulseScale");
    getStaticParam(&mIsUseDownImpulse_s, "IsUseDownImpulse");
    getAITreeVariable(&mIsChangeableStateFreeFall_a, "IsChangeableStateFreeFall");
}

// NON_MATCHING: The compiler emits a comparison and selection instead of a floating-point
// maximum for the upward speed. Both propagate NaN and map either signed zero to +0.
void AnimalPlayASAndKeepOnGround::calc_() {
    PlayASForAnimalUnit::calc_();
    auto* controller = mActor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }
    if (!*mIsUseDownImpulse_s)
        return;
    if (controller->getState() != 1) {
        mDownImpulseTimer.reset(15.0f);
        return;
    }

    mDownImpulseTimer.update();
    const auto get_velocity = [controller] {
        sead::Vector3f velocity;
        controller->getLinearVelocity(&velocity);
        return velocity;
    };
    if (mDownImpulseTimer.value <= sead::Mathf::epsilon()) {
        if (get_velocity().dot(controller->mGravityDir) < 0.0f) {
            auto opposite = -get_velocity();
            const f32 speed = opposite.normalize();
            controller->addImpulse(opposite * controller->getMass() * speed * 0.4f);
        }
    } else {
        const f32 scale = *mDownImpulseScale_s;
        const f32 speed_y = get_velocity().y;
        const f32 impulse = sead::Mathf::max(scale, speed_y <= 0.0f ? 0.0f : speed_y);
        controller->addImpulse(controller->mGravityDir * controller->getMass() * impulse);
    }
}

}  // namespace uking::action
