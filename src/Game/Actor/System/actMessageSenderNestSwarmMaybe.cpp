#include "Game/Actor/System/actMessageSenderNestSwarmMaybe.h"

namespace uking::act {

void* MessageSenderNestSwarmMaybe::getUserData() {
    return &mPayload;
}

}  // namespace uking::act
