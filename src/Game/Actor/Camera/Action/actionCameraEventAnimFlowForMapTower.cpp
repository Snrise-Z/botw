#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowForMapTower.h"

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/actCamera.h"

namespace uking::ui {

/// Writes the name of the location at @a pos (a demo camera helper).
void findLocationType3NameForPosition(f32 distance, sead::FixedSafeString<16>* out,
                                      const sead::Vector3f* pos);

}  // namespace uking::ui

namespace uking::action {

CameraEventAnimFlowForMapTower::CameraEventAnimFlowForMapTower(const InitArg& arg)
    : CameraEventAnimFlow(arg) {}

// NON_MATCHING: the compiler emits the derived deleting destructor as a call to the base
// destructor instead of inlining it, so the destructor and its thunks are shorter than the
// original's; the destruction performed is identical.
CameraEventAnimFlowForMapTower::~CameraEventAnimFlowForMapTower() = default;

// NON_MATCHING: the three components of the camera transformation are loaded and stored in a
// different order (the compiler batches two of them into a pair store). The logic is identical.
void CameraEventAnimFlowForMapTower::getSceneName(sead::BufferedSafeString* name) {
    *name = sead::SafeString("");

    auto* camera = uking::act::getCameraActor(this);
    if (!camera)
        return;

    sead::Vector3f pos = camera->getControlBlock().getCurrentMtx().getTranslation();

    sead::FixedSafeString<16> location;
    uking::ui::findLocationType3NameForPosition(10.0f, &location, &pos);

    name->appendWithFormat("%s-%s", mSceneName.cstr(), location.cstr());
}

}  // namespace uking::action
