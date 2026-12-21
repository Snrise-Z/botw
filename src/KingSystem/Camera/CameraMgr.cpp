#include "KingSystem/Camera/CameraMgr.h"

namespace ksys {

SEAD_SINGLETON_DISPOSER_IMPL(CameraMgr)

CameraMgr::~CameraMgr() {}

bool CameraMgr::init(const s32* ids) {
    mCameras[0].set(ids[0]);
    mCameras[1].set(ids[1]);
    return true;
}

sead::LookAtCamera* CameraMgr::getLookAtCamera() const {
    return mCameras[0].getLookAtCamera();
}

void CameraMgr::preCalc() {}

}  // namespace ksys
