#include "Game/Actor/AI/behaviorSetStaticSystemGroupHandler.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace uking::behavior {

SetStaticSystemGroupHandler::SetStaticSystemGroupHandler(const InitArg& arg) : Behavior(arg) {}

bool SetStaticSystemGroupHandler::init_(sead::Heap*) {
    return true;
}

void SetStaticSystemGroupHandler::enter() {
    if (*mType != 1)
        return;

    auto* handler = ksys::phys::System::instance()->getSystemGroupHandler(
        ksys::phys::ContactLayerType::Entity, 2);
    if (!handler)
        return;

    if (auto* physics = mActor->getPhysics())
        physics->assignSystemGroupHandler(handler);
}

void SetStaticSystemGroupHandler::calc() {}

void SetStaticSystemGroupHandler::leave() {
    if (!*mOnLeaveReset)
        return;

    if (auto* physics = mActor->getPhysics()) {
        physics->assignSystemGroupHandler(physics->getSystemGroupHandler(0));
        physics->assignSystemGroupHandler(physics->getSystemGroupHandler(1));
    }
}

void SetStaticSystemGroupHandler::loadParams() {
    getS32(&mType, "Type");
    getBool(&mOnLeaveReset, "OnLeaveReset");
}

}  // namespace uking::behavior
