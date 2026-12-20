#define MESSAGE_SENDER_PRIEST_BOSS_IRON_BALL_CTRL_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/AI/aiMessageSenderPriestBossIronBallCtrl.h"

namespace uking::ai {

void* MessageSenderPriestBossIronBallCtrl::getUserData() {
    return &mPayload;
}

MessageSenderPriestBossIronBallCtrl::~MessageSenderPriestBossIronBallCtrl() = default;

}  // namespace uking::ai
