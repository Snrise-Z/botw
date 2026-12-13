#include "Game/Actor/System/actMessageSenderLifted.h"

namespace uking::act {

void* MessageSenderLifted::getUserData() {
    return &mPayload;
}

}  // namespace uking::act
