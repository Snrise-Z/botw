#include "Game/Actor/AI/aiMessageSenderAwarenessNoticeMaybe.h"

namespace uking::ai {

MessageSenderAwarenessNoticeMaybe::~MessageSenderAwarenessNoticeMaybe() = default;

void* MessageSenderAwarenessNoticeMaybe::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
