#include "Game/Actor/AI/aiMessageSenderPriestBossPhaseEndState.h"

namespace uking::ai {

MessageSenderPriestBossPhaseEndState::~MessageSenderPriestBossPhaseEndState() = default;

void* MessageSenderPriestBossPhaseEndState::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
