#include "Game/Actor/Action/actionMessageSenderBallOperateMaybe.h"

namespace uking::action {

void* MessageSenderBallOperateMaybe::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
