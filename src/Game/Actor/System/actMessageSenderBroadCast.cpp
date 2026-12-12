#include "Game/Actor/System/actMessageSenderBroadCast.h"

namespace uking::act {

void* MessageSenderBroadCast::getUserData() {
    return &mPayload;
}

}  // namespace uking::act
