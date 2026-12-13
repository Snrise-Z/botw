#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class LookAtCamera;
}

namespace ksys {
class LookAtCameraSwitcher;
}

namespace cam {

// Remove / add a look-at camera registration. The camera keeps a list of the switchers it is
// registered with, so both operations take the camera as their first argument.
void removeLookAtCameraRegistration(sead::LookAtCamera* camera, s32 id);
void addLookAtCameraRegistration(sead::LookAtCamera* camera, s32 id, s32 index);

// Return the currently selected look-at camera, or null if none is selected.
sead::LookAtCamera* getLookAtCamera(const ksys::LookAtCameraSwitcher* switcher);

}  // namespace cam

namespace ksys {

// Holds the two look-at cameras that can be selected for a CameraS1.
class LookAtCameraSwitcher {
public:
    explicit LookAtCameraSwitcher(s32 id);
    virtual ~LookAtCameraSwitcher();

private:
    s32 mId;                                     // 0x8
    s32 mSelectedCameraIndex = -1;               // 0xc
    sead::LookAtCamera* mLookAtCameras[2] = {};  // 0x10
};
KSYS_CHECK_SIZE_NX150(LookAtCameraSwitcher, 0x20);

}  // namespace ksys
