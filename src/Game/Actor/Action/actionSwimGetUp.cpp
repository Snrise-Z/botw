#include "Game/Actor/Action/actionSwimGetUp.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

SwimGetUp::SwimGetUp(const InitArg& arg) : GetUp(arg) {}

SwimGetUp::~SwimGetUp() = default;

void SwimGetUp::enter_(ksys::act::ai::InlineParamPack* params) {
    GetUp::enter_(params);
    mCCAccessor.saveFlags(mActor->getCharacterController());
}

void SwimGetUp::leave_() {
    GetUp::leave_();
    mCCAccessor.restoreSavedFlags(mActor->getCharacterController());
}

void SwimGetUp::loadParams_() {
    GetUp::loadParams_();
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
    getStaticParam(&mUnderWaterDepth_s, "UnderWaterDepth");
}

// NON_MATCHING: the depth comparison uses an equivalent but differently encoded branch.
void SwimGetUp::calc_() {
    GetUp::calc_();

    ksys::phys::CharacterController* cc = mActor->getCharacterController();
    if (uking::act::isCharacterState0(cc))
        return;

    f32 depth = 0.0f;
    if (mActor->getInWater()) {
        const f32 pos_y = mActor->getMtx().getTranslation().y;
        const f32 surface_y = mActor->getWaterSurfaceY();
        depth = surface_y - pos_y;
    }

    if (depth < *mUnderWaterDepth_s)
        return;

    updateFloatVerticalVelocity();
}

void SwimGetUp::updateFloatVerticalVelocity() {
    ksys::phys::CharacterController* cc = mActor->getCharacterController();
    if (!cc)
        return;

    uking::act::ensureFreeMovingState(cc);

    const f32 velocity_y = mActor->getVelocity().y;
    f32 depth = 0.0f;
    if (mActor->getInWater()) {
        const f32 pos_y = mActor->getMtx().getTranslation().y;
        const f32 surface_y = mActor->getWaterSurfaceY();
        depth = surface_y - pos_y;
    }

    f32 vertical_speed;
    uking::ai::calcFloatVerticalSpeed(velocity_y, depth, *mFloatDepth_s, *mInWaterDepth_s,
                                      *mFloatRadius_s, *mFloatCycleTime_s, *mChangeDepthSpeed_s,
                                      &vertical_speed);

    sead::Vector3f velocity = mActor->getVelocity();
    velocity.y = vertical_speed;
    uking::act::setCharacterControllerFrameVelocity(cc, velocity);
}

}  // namespace uking::action
