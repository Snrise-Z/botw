#include "Game/Actor/AI/aiMessageSenderPriestBossFormation.h"

namespace uking::ai {

MessageSenderPriestBossFormation::~MessageSenderPriestBossFormation() = default;

void* MessageSenderPriestBossFormation::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
