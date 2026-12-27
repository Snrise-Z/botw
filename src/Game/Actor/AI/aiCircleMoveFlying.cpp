#include "Game/Actor/AI/aiCircleMoveFlying.h"
#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

CircleMoveFlying::CircleMoveFlying(const InitArg& arg) : CircleMoveInFluid(arg) {}

CircleMoveFlying::~CircleMoveFlying() = default;

bool CircleMoveFlying::init_(sead::Heap* heap) {
    return CircleMoveInFluid::init_(heap);
}

void CircleMoveFlying::enter_(ksys::act::ai::InlineParamPack* params) {
    CircleMoveInFluid::enter_(params);
}

void CircleMoveFlying::calc_() {
    CircleMoveInFluid::calc_();
}

void CircleMoveFlying::setCircleRadii(f32 radius_x, f32 radius_z, f32 rate) {
    const f32 height = *mRandRangeY_s + *mRandRangeYOffest_s;
    const f32 limit = sead::Mathf::sqrt(height * height + sead::Mathf::square(29.0f));
    mRadiusX = (limit > radius_x ? radius_x : limit) * rate;
    mRadiusZ = (limit > radius_z ? radius_z : limit) * rate;
}

void CircleMoveFlying::initCenterPos() {
    sead::Vector3f pos;
    if (*mIsUseHomePos_s)
        mActor->getHomePos(&pos);
    else
        mActor->getMtx().getTranslation(pos);
    mCenterPos = pos;
}

void CircleMoveFlying::leave_() {
    CircleMoveInFluid::leave_();
}

void CircleMoveFlying::loadParams_() {
    CircleMoveInFluid::loadParams_();
    getStaticParam(&mIsCheckSafetyAreaRadius_s, "IsCheckSafetyAreaRadius");
    getStaticParam(&mIsUseHomePos_s, "IsUseHomePos");
}

}  // namespace uking::ai
