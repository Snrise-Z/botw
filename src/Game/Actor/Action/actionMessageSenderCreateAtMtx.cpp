#include "Game/Actor/Action/actionMessageSenderCreateAtMtx.h"

namespace uking::action {

void* MessageSenderCreateAtMtx::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
