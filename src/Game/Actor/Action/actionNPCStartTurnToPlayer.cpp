#include "Game/Actor/Action/actionNPCStartTurnToPlayer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

NPCStartTurnToPlayer::NPCStartTurnToPlayer(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCStartTurnToPlayer::~NPCStartTurnToPlayer() = default;

bool NPCStartTurnToPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the MessageType temporary is placed in a different stack slot (and is therefore
// addressed through the stack pointer instead of the frame pointer); everything else is
// identical. Codegen only.
bool NPCStartTurnToPlayer::oneShot_() {
    mValue = *mTurnRange_d * 0.5f;

    sendMessageMaybe(*mActor->getMesTransceiverId(), ksys::MessageType(0x8000078), &mValue);

    return true;
}

void NPCStartTurnToPlayer::loadParams_() {
    getDynamicParam(&mTurnRange_d, "TurnRange");
}

}  // namespace uking::action
