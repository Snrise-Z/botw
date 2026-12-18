#include "Game/Actor/AI/aiMessageSenderPriestBossModeChanged.h"

namespace uking::ai {

void* MessageSenderPriestBossModeChanged::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
