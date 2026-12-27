#include "Game/Actor/AI/behaviorDisableBoneController.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::behavior {

DisableBoneController::DisableBoneController(const InitArg& arg) : Behavior(arg) {}

DisableBoneController::~DisableBoneController() = default;

bool DisableBoneController::init_(sead::Heap*) {
    return true;
}

void DisableBoneController::enter() {}

void DisableBoneController::calc() {
    ai::clearBoneControlLookAt(mActor);
}

void DisableBoneController::leave() {}

void DisableBoneController::loadParams() {}

}  // namespace uking::behavior
