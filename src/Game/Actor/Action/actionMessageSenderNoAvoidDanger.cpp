#include "Game/Actor/Action/actionMessageSenderNoAvoidDanger.h"

namespace uking::action {

void* MessageSenderNoAvoidDanger::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
