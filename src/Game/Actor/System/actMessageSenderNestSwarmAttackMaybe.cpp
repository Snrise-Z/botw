#include "Game/Actor/System/actMessageSenderNestSwarmAttackMaybe.h"

namespace uking::act {

void* MessageSenderNestSwarmAttackMaybe::getUserData() {
    return &mPayload;
}

}  // namespace uking::act
