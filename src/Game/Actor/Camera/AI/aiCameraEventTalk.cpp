#include "Game/Actor/Camera/AI/aiCameraEventTalk.h"

namespace uking::ai {

CameraEventTalk::CameraEventTalk(const InitArg& arg)
    : CameraEvent(arg), mSoundListenerMode(1), mCtrlMode(2) {}

bool CameraEventTalk::m44() const {
    return true;
}

f32 CameraEventTalk::getHeightOffset() const {
    return 0.0f;
}

bool CameraEventTalk::isAutoMode() const {
    return false;
}

f32 CameraEventTalk::getCount() const {
    return -1.0f;
}

bool CameraEventTalk::isNoConnect() const {
    return getCount() == 0.0f;
}

void CameraEventTalk::initSavePoint() {}

void CameraEventTalk::initCameraPose() {}

void CameraEventTalk::addAutoParamsMaybe() {}

void CameraEventTalk::addManualParamsMaybe() {}

}  // namespace uking::ai
