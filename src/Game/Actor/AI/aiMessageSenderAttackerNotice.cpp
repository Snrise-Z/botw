#include "Game/Actor/AI/aiMessageSenderAttackerNotice.h"

namespace uking::ai {

MessageSenderAttackerNotice::~MessageSenderAttackerNotice() = default;

void* MessageSenderAttackerNotice::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
