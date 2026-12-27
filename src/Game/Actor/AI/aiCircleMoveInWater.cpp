#include "Game/Actor/AI/aiCircleMoveInWater.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

CircleMoveInWater::CircleMoveInWater(const InitArg& arg) : CircleMoveInFluid(arg) {}

CircleMoveInWater::~CircleMoveInWater() = default;

bool CircleMoveInWater::init_(sead::Heap* heap) {
    return CircleMoveInFluid::init_(heap);
}

void CircleMoveInWater::enter_(ksys::act::ai::InlineParamPack* params) {
    CircleMoveInFluid::enter_(params);
}

void CircleMoveInWater::calc_() {
    f32 depth = 0.0f;
    if (mActor->getInWater()) {
        const f32 y = mActor->getMtx().getTranslation().y;
        depth = mActor->getWaterSurfaceY() - y;
    }
    if (depth < *mAllowMoveWaterDepth_s)
        mReverse = !mReverse;
    CircleMoveInFluid::calc_();
}

// The dynamic target supplies the center every frame, so there is no initial position to cache.
void CircleMoveInWater::initCenterPos() {}

void CircleMoveInWater::getCenterPos(sead::Vector3f* out) const {
    out->set(*mTargetPos_d);
}

void CircleMoveInWater::leave_() {
    CircleMoveInFluid::leave_();
}

void CircleMoveInWater::loadParams_() {
    CircleMoveInFluid::loadParams_();
    getStaticParam(&mAllowMoveWaterDepth_s, "AllowMoveWaterDepth");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
