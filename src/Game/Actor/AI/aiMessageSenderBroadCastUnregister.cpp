#include "Game/Actor/AI/aiMessageSenderBroadCastUnregister.h"

namespace uking::ai {

MessageSenderBroadCastUnregister::~MessageSenderBroadCastUnregister() = default;

void* MessageSenderBroadCastUnregister::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
