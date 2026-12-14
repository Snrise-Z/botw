#include "Game/Actor/Action/actionMessageSenderLightningStun.h"

namespace uking::action {

void* MessageSenderLightningStun::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
