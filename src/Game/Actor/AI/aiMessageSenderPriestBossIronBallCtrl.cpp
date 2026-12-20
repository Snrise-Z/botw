#include "Game/Actor/AI/aiMessageSenderPriestBossIronBallCtrl.h"

namespace uking::ai {

void* MessageSenderPriestBossIronBallCtrl::getUserData() {
    return &mPayload;
}

MessageSenderPriestBossIronBallCtrl::~MessageSenderPriestBossIronBallCtrl() = default;

}  // namespace uking::ai
