#include "Game/Actor/Camera/Action/actionCameraEvent.h"

#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraEvent::CameraEvent(const InitArg& arg) : CameraAction(arg) {}

bool CameraEvent::initImpl_(sead::Heap* heap) {
    return initEventImpl_(heap);
}

void CameraEvent::enterImpl_(ksys::act::ai::InlineParamPack* params) {
    if (auto* camera = uking::act::getCamera(this))
        uking::act::commitCameraStateOffsets(camera);
    enterEventImpl_();
}

void CameraEvent::calcImpl_() {
    calcEventImpl_();
}

void CameraEvent::leaveImpl_() {
    leaveEventImpl_();
}

void CameraEvent::loadParamsImpl_() {
    loadEventParamsImpl_();
}

s32 CameraEvent::getSoundListenerMode() const {
    return 1;
}

void CameraEvent::updateFramesSinceEvent() {
    if (auto* camera = uking::act::getCamera(this))
        camera->getSnapshotState().mFramesSinceEvent = 0;
}

bool CameraEvent::initEventImpl_(sead::Heap* heap) {
    return true;
}

void CameraEvent::enterEventImpl_() {}

void CameraEvent::calcEventImpl_() {}

void CameraEvent::leaveEventImpl_() {}

void CameraEvent::loadEventParamsImpl_() {}

}  // namespace uking::action
