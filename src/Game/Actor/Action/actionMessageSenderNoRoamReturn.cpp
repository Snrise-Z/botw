#include "Game/Actor/Action/actionMessageSenderNoRoamReturn.h"

namespace uking::action {

void* MessageSenderNoRoamReturn::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
