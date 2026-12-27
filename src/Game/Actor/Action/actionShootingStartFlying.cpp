#include "Game/Actor/Action/actionShootingStartFlying.h"

#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Camera/ProjLookAtCamera.h"

namespace uking::action {

ShootingStartFlying::ShootingStartFlying(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ShootingStartFlying::~ShootingStartFlying() = default;

bool ShootingStartFlying::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ShootingStartFlying::enter_(ksys::act::ai::InlineParamPack* params) {
    mOnScreenTime = 0.0f;
    mTotalTime = 0.0f;
    mZeroVelocityTime = 0.0f;

    sead::Vector3f dir;
    cam::getCameraLookVectorMaybe(&dir);
    dir.y = 0.0f;
    dir.normalize();

    const f32 min_speed = *mInitialVelocityMin_s;
    const f32 max_speed = *mInitialVelocityMax_s;
    const f32 speed = sead::GlobalRandom::instance()->getF32Range(min_speed, max_speed);
    sead::Vector3f velocity = dir * (speed * 30.0f);
    const f32 half_angle = *mInitialAngleRange_s * 0.5f;
    const f32 angle = sead::GlobalRandom::instance()->getF32Range(-half_angle, half_angle);
    sead::Quatf quat;
    quat.setAxisRadian(sead::Vector3f::ey, angle);
    sead::Matrix33f rotation;
    rotation.fromQuat(quat);
    velocity.rotate(rotation);
    mActor->setLinearAndAngularVelocity(velocity, sead::Vector3f::zero);
}

void ShootingStartFlying::leave_() {
    ksys::act::ai::Action::leave_();
}

void ShootingStartFlying::loadParams_() {
    getStaticParam(&mInitialVelocityMax_s, "InitialVelocityMax");
    getStaticParam(&mInitialVelocityMin_s, "InitialVelocityMin");
    getStaticParam(&mInitialAngleRange_s, "InitialAngleRange");
    getStaticParam(&mLookSuccessRate_s, "LookSuccessRate");
    getStaticParam(&mMaxWaterDepth_s, "MaxWaterDepth");
    getStaticParam(&mGravity_s, "Gravity");
}

bool ShootingStartFlying::isActorOnScreen() {
    auto* camera = ksys::CameraMgr::instance()->getLookAtCamera();
    if (!camera)
        return false;

    sead::Vector3f look;
    camera->getLookVectorByMatrix(&look);
    const bool is_in_front =
        (mActor->getMtx().getTranslation() - camera->getPos()).dot(look) < 0.0f;
    if (!is_in_front)
        return false;

    auto* viewport = ksys::CameraMgr::instance()->getViewport();
    if (!viewport)
        return false;

    sead::PerspectiveProjection projection;
    cam::setupProjectionFromCamera(static_cast<ksys::ProjLookAtCamera*>(camera), &projection);

    sead::Vector2f screen_pos;
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    camera->projectByMatrix(&screen_pos, pos, projection, *viewport);
    screen_pos.x /= viewport->getSizeX();
    screen_pos.y /= viewport->getSizeY();
    if (screen_pos.x > -0.5f && screen_pos.x < 0.5f)
        return screen_pos.y > -0.5f && screen_pos.y < 0.5f;
    return false;
}

void ShootingStartFlying::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
