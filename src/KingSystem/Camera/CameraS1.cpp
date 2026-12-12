#include "KingSystem/Camera/CameraS1.h"

namespace ksys {

CameraS1::CameraS1(s32 id) : mSwitcher(id) {}

CameraS1::~CameraS1() {}

void CameraS1::set(s32 id) {
    mId = id;
}

sead::LookAtCamera* CameraS1::getLookAtCamera() const {
    return cam::getLookAtCamera(&mSwitcher);
}

}  // namespace ksys
