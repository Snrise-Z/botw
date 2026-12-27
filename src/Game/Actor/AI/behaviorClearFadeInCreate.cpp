#include "Game/Actor/AI/behaviorClearFadeInCreate.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

ClearFadeInCreate::ClearFadeInCreate(const InitArg& arg) : Behavior(arg) {}

ClearFadeInCreate::~ClearFadeInCreate() = default;

bool ClearFadeInCreate::init_(sead::Heap*) {
    return true;
}

void ClearFadeInCreate::enter() {
    mActor->clearFadeInCreate();
}

void ClearFadeInCreate::leave() {}

}  // namespace uking::behavior
