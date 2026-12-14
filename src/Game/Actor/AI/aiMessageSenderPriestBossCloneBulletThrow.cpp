#include "Game/Actor/AI/aiMessageSenderPriestBossCloneBulletThrow.h"

namespace uking::ai {

MessageSenderPriestBossCloneBulletThrow::~MessageSenderPriestBossCloneBulletThrow() = default;

void* MessageSenderPriestBossCloneBulletThrow::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
