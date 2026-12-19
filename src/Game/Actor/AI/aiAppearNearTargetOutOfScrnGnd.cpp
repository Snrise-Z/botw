#include "Game/Actor/AI/aiAppearNearTargetOutOfScrnGnd.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiAppearFromTarget.h"
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::ai {

AppearNearTargetOutOfScrnGnd::AppearNearTargetOutOfScrnGnd(const InitArg& arg)
    : AppearFromTarget(arg) {}

AppearNearTargetOutOfScrnGnd::~AppearNearTargetOutOfScrnGnd() = default;

bool AppearNearTargetOutOfScrnGnd::init_(sead::Heap* heap) {
    return AppearFromTarget::init_(heap);
}

void AppearNearTargetOutOfScrnGnd::enter_(ksys::act::ai::InlineParamPack* params) {
    AppearFromTarget::enter_(params);
}

void AppearNearTargetOutOfScrnGnd::calc_() {
    AppearFromTarget::calc_();
}

void AppearNearTargetOutOfScrnGnd::leave_() {
    AppearFromTarget::leave_();
}

void AppearNearTargetOutOfScrnGnd::loadParams_() {
    AppearFromTarget::loadParams_();
}

// NON_MATCHING: pure codegen difference. The compiler reorders the length computation, the
// negation and the stores, and encodes the two epsilon comparisons with different condition
// codes; the resulting direction is identical.
void AppearNearTargetOutOfScrnGnd::getAppearDir(sead::Vector3f* out) {
    sead::Vector3f dir;
    cam::getCameraLookVectorMaybe(&dir);
    dir.y = 0.0f;

    const f32 len_sq = dir.squaredLength();
    if (len_sq > sead::Mathf::epsilon() || len_sq < -sead::Mathf::epsilon()) {
        dir = -dir;
        dir.normalize();
    } else {
        dir = sead::Vector3f::zero;
    }

    *out = dir;
}

void AppearNearTargetOutOfScrnGnd::getAppearBasePos(sead::Vector3f* out) {
    cam::getCameraPositionMaybe(out);
}

bool AppearNearTargetOutOfScrnGnd::isValidAppearPos(const sead::Vector3f& pos) {
    return !cam::isInCameraFrustum(pos);
}

}  // namespace uking::ai
