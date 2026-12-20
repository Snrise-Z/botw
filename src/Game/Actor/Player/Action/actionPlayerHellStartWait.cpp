#include "Game/Actor/Player/Action/actionPlayerHellStartWait.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Event/eventDemoCall.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

PlayerHellStartWait::PlayerHellStartWait(const InitArg& arg) : PlayerAction(arg) {}

PlayerHellStartWait::~PlayerHellStartWait() = default;

// NON_MATCHING: pure codegen. The compiler keeps the player pointer in an extra callee-saved
// register instead of reloading it from the action, so the frame is 16 bytes larger; the
// conditions, the stored hell type, the flags and the control flow are identical.
void PlayerHellStartWait::enter_(ksys::act::ai::InlineParamPack* params) {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        if (player->mStateFlags & 0x400) {
            player->mHellType = 1;
        } else if (player->getDamageMgr()->getDamageType() == 0x21 ||
                   uking::StageInfo::isRemainsFire()) {
            player->mHellType = 2;
        } else if (player->mHellType != 3) {
            player->mHellType = 0;
        }
    }

    PlayerAction::enter_(params);

    if (static_cast<uking::act::Player*>(mActor)->mHellType == 1) {
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x400;
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 |= 0x400000;
    }
}

void PlayerHellStartWait::leave_() {
    ksys::evt::Manager::instance()->setEventStartWaitActive(false);
}

void PlayerHellStartWait::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mStateLock.lock();
        player->mStateFlags2 |= 0x8;
        player->mStateLock.unlock();
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();
    uking::event::callPlayerRespawnEvent(static_cast<uking::act::Player*>(mActor));
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags7 |= 0x10;
}

bool PlayerHellStartWait::isChangeable() const {
    return false;
}

}  // namespace uking::action
