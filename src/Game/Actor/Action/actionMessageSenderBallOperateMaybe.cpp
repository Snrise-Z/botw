#include "Game/Actor/Action/actionMessageSenderBallOperateMaybe.h"

namespace uking::action {

MessageSenderBallOperateMaybe::~MessageSenderBallOperateMaybe() = default;

void* MessageSenderBallOperateMaybe::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
