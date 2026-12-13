#include "Game/Actor/Camera/AI/aiCameraEvent.h"

namespace uking::ai {

CameraEvent::CameraEvent(const InitArg& arg) : CameraAI(arg) {}

bool CameraEvent::initImpl_(sead::Heap* heap) {
    return initEventImpl_(heap);
}

void CameraEvent::enterImpl_(ksys::act::ai::InlineParamPack* params) {
    enterEventImpl_(params);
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

bool CameraEvent::initEventImpl_(sead::Heap* heap) {
    return true;
}

void CameraEvent::enterEventImpl_(ksys::act::ai::InlineParamPack* params) {}

void CameraEvent::calcEventImpl_() {}

void CameraEvent::leaveEventImpl_() {}

void CameraEvent::loadEventParamsImpl_() {}

}  // namespace uking::ai
