#include "Game/Actor/Action/actionTargetCircleSwim.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

TargetCircleSwim::TargetCircleSwim(const InitArg& arg) : TargetCircle(arg) {}

TargetCircleSwim::~TargetCircleSwim() = default;

void TargetCircleSwim::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetCircle::enter_(params);
    playAS("SideSwim", false, 0, 0, -1.0f);
    mCCAccessor.saveMotionType(mActor->getCharacterController());
}

void TargetCircleSwim::leave_() {
    TargetCircle::leave_();
    mCCAccessor.resetMotionType(mActor->getCharacterController());
}

void TargetCircleSwim::loadParams_() {
    TargetCircle::loadParams_();
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
}

void TargetCircleSwim::applyMoveVelocity(ksys::phys::CharacterController* cc,
                                         const sead::Vector3f& velocity, f32 speed) {
    uking::act::ensureFreeMovingState(cc);

    f32 vertical_speed = 0.0f;
    auto* actor = mActor;
    const f32 velocity_y = actor->getVelocity().y;
    f32 water_depth = 0.0f;
    if (actor->getInWater()) {
        const f32 pos_y = actor->getMtx().getTranslation().y;
        water_depth = actor->getWaterSurfaceY() - pos_y;
    }

    uking::ai::calcFloatVerticalSpeed(velocity_y, water_depth, *mFloatDepth_s, *mInWaterDepth_s,
                                      0.1f, 30.0f, -1.0f, &vertical_speed);

    sead::Vector3f out = velocity;
    out.x *= speed;
    out.z *= speed;
    out.y = vertical_speed;

    if (uking::act::isCharacterState0(cc))
        uking::act::setCharacterControllerMoveSpeedAndVelocity(cc, velocity, speed);
    else
        uking::act::setCharacterControllerFrameVelocity(cc, out);
}

}  // namespace uking::action
