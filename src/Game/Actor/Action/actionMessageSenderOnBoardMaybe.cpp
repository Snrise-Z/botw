#include "Game/Actor/Action/actionMessageSenderOnBoardMaybe.h"

namespace uking::action {

void* MessageSenderOnBoardMaybe::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
