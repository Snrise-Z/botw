#include "Game/Actor/Camera/actCameraTargetLink.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

void CameraTargetLink::setActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor || !accessor->hasProc())
        return;

    accessor->linkAcquire(&mProcLink);
    mObject = nullptr;
    mType = 1;
}

void CameraTargetLink::setPreActor(ksys::map::Object* object) {
    if (!object)
        return;

    mProcLink.reset();
    mObject = object;
    mType = 2;
}

}  // namespace uking::act
