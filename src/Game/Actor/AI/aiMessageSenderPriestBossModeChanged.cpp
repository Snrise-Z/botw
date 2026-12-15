#include "Game/Actor/AI/aiMessageSenderPriestBossModeChanged.h"

namespace uking::ai {

MessageSenderPriestBossModeChanged::~MessageSenderPriestBossModeChanged() = default;

void* MessageSenderPriestBossModeChanged::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
