#include "Game/Actor/Camera/Action/actionCameraMotorcycleLockOnEmpty.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

CameraMotorcycleLockOnEmpty::CameraMotorcycleLockOnEmpty(const InitArg& arg)
    : CameraAction(arg), mTargetLongitude(act::normalizeAngleDeg(0.0f)),
      mTargetLatitude(act::normalizeAngleDeg(0.0f)), mLongitude(act::normalizeAngleDeg(0.0f)),
      mLatitude(act::normalizeAngleDeg(0.0f)), mLongitudeOffset(act::normalizeAngleDeg(0.0f)),
      mLatitudeOffset(act::normalizeAngleDeg(0.0f)) {}

void CameraMotorcycleLockOnEmpty::updateSpeedRate() {
    ksys::act::ActorLinkConstDataAccess horse;
    act::acquirePlayerHorseForCamera(&horse);
    if (!horse.hasProc())
        return;

    const auto& velocity = ksys::act::acc::getVelocity(horse);
    if (act::isInvalidVec(velocity))
        return;

    if (*mSpeedMin_s != *mSpeedMax_s) {
        f32 min = 0.0f;
        f32 max = 0.0f;
        act::sortMinMax(*mSpeedMin_s, *mSpeedMax_s, &min, &max);
        const f32 speed = sead::Mathf::clamp2(min, velocity.length(), max);
        mSpeedRate = (speed - min) / (max - min);
    } else {
        mSpeedRate = 0.5f;
    }
}

}  // namespace uking::action
