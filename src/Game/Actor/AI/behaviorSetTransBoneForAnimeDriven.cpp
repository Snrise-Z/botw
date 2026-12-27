#include "Game/Actor/AI/behaviorSetTransBoneForAnimeDriven.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

SetTransBoneForAnimeDriven::SetTransBoneForAnimeDriven(const InitArg& arg) : Behavior(arg) {}

bool SetTransBoneForAnimeDriven::init_(sead::Heap*) {
    return true;
}

void SetTransBoneForAnimeDriven::enter() {
    if (!mActor->getModel())
        return;
    if (auto* as_list = mActor->getASList())
        as_list->setAnimDrivenBoneName(mTransBoneName);
}

void SetTransBoneForAnimeDriven::calc() {}

void SetTransBoneForAnimeDriven::leave() {
    if (auto* as_list = mActor->getASList())
        as_list->updateBoneIndex();
}

void SetTransBoneForAnimeDriven::loadParams() {
    getString(&mTransBoneName, "TransBoneName");
}

}  // namespace uking::behavior
