#include "KingSystem/Camera/LookAtCameraSwitcher.h"

namespace ksys {

LookAtCameraSwitcher::LookAtCameraSwitcher(s32 id) : mId(id) {}

LookAtCameraSwitcher::~LookAtCameraSwitcher() {
    cam::removeLookAtCameraRegistration(mLookAtCameras[0], mId);
    cam::removeLookAtCameraRegistration(mLookAtCameras[1], mId);
}

}  // namespace ksys
