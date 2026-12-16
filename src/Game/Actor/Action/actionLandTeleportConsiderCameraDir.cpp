#include "Game/Actor/Action/actionLandTeleportConsiderCameraDir.h"

#include <math/seadVector.h>
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::action {

LandTeleportConsiderCameraDir::LandTeleportConsiderCameraDir(const InitArg& arg)
    : LandTeleport(arg) {}

LandTeleportConsiderCameraDir::~LandTeleportConsiderCameraDir() = default;

bool LandTeleportConsiderCameraDir::init_(sead::Heap* heap) {
    return LandTeleport::init_(heap);
}

void LandTeleportConsiderCameraDir::enter_(ksys::act::ai::InlineParamPack* params) {
    LandTeleport::enter_(params);
}

void LandTeleportConsiderCameraDir::leave_() {
    LandTeleport::leave_();
}

void LandTeleportConsiderCameraDir::loadParams_() {
    LandTeleport::loadParams_();
    getStaticParam(&mCameraDirCoeff_s, "CameraDirCoeff");
}

void LandTeleportConsiderCameraDir::calc_() {
    LandTeleport::calc_();
}

sead::Vector3f* LandTeleportConsiderCameraDir::getTeleportPos() {
    return &mTeleportPosWithCameraDir;
}

void LandTeleportConsiderCameraDir::updateTeleportPos() {
    LandTeleport::updateTeleportPos();

    const sead::Vector3f base_pos = *LandTeleport::getTeleportPos();

    sead::Vector3f dir;
    cam::getCameraLookVectorMaybe(&dir);
    dir.y = 0.0f;
    dir.normalize();

    mTeleportPosWithCameraDir = base_pos + dir * (*mCameraDirCoeff_s);
}

}  // namespace uking::action
