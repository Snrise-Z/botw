#include "Game/Actor/Camera/AI/aiCameraEditRoot.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actEditCamera.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

CameraEditRoot::CameraEditRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool CameraEditRoot::init_(sead::Heap* heap) {
    mFlags.set(Flag::Changeable);
    return true;
}

void CameraEditRoot::calc_() {
    uking::act::Camera* camera = nullptr;
    auto* actor = mActor;
    if (actor && sead::IsDerivedFrom<uking::act::EditCamera>(actor))
        static_cast<uking::act::EditCamera*>(actor)->getCamera(&camera);

    sead::FixedSafeString<128> name(uking::act::sDefaultCameraPackName);
    if (camera) {
        camera->applyHighestPriorityCameraPackRequest();
        name.format("%s", camera->getCameraPackNameMaybe());
    }

    if (!isCurrentChild(name.cstr()))
        changeChild(name.cstr(), nullptr);
}

}  // namespace uking::ai
