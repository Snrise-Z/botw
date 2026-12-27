#include "Game/Actor/actCameraActorHolder.h"

#include "Game/Actor/Camera/actCamera.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"

namespace uking::act {

SEAD_SINGLETON_DISPOSER_IMPL(CameraActorHolder)

CameraActorHolder* CameraActorHolder::getInstance() {
    return instance();
}

void CameraActorHolder::acquireCameraActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (accessor)
        accessor->acquire(mCamera);
}

void CameraActorHolder::acquireCameraActorCopy(ksys::act::ActorLinkConstDataAccess* accessor) {
    acquireCameraActor(accessor);
}

Camera* CameraActorHolder::getCameraActorIfAccessSafe() {
    if (!mCamera)
        return nullptr;
    auto* mgr = ksys::act::BaseProcMgr::instance();
    if (!mgr || !mgr->isAccessingProcSafe(mCamera, nullptr))
        return nullptr;
    return mCamera;
}

Camera* CameraActorHolder::getCameraActor() {
    return getCameraActorIfAccessSafe();
}

bool CameraActorHolder::setCameraActor(Camera* camera) {
    if (mCamera)
        return false;
    mCamera = camera;
    return true;
}

void CameraActorHolder::clearCameraActorIfSame(Camera* camera) {
    if (mCamera == camera)
        mCamera = nullptr;
}

}  // namespace uking::act
