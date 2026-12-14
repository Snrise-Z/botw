#include "Game/Actor/AI/aiMessageSenderPriestBossIronBallCtrl.h"

namespace uking::ai {

MessageSenderPriestBossIronBallCtrl::~MessageSenderPriestBossIronBallCtrl() = default;

void* MessageSenderPriestBossIronBallCtrl::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
