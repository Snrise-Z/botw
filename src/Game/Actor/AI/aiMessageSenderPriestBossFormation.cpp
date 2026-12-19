#include "Game/Actor/AI/aiMessageSenderPriestBossFormation.h"

namespace uking::ai {

void* MessageSenderPriestBossFormation::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
