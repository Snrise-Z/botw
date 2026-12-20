#include "Game/Actor/AI/aiBeeSwarmRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

BeeSwarmRoot::BeeSwarmRoot(const InitArg& arg) : SwarmRoot(arg) {}

// NON_MATCHING: the temporary MessageType is placed in a different stack slot than in the
// original, so the address passed to sendMessageMaybe is materialised differently; the calls,
// conditions and values are identical.
BeeSwarmRoot::~BeeSwarmRoot() {
    auto& link = mActor->getCreateArgBaseProcLink();
    if (link.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x0300000d),
                                 nullptr, false);
    }
}

bool BeeSwarmRoot::init_(sead::Heap* heap) {
    return SwarmRoot::init_(heap);
}

void BeeSwarmRoot::calc_() {
    SwarmRoot::calc_();
}

void BeeSwarmRoot::leave_() {
    SwarmRoot::leave_();
}

void BeeSwarmRoot::loadParams_() {
    SwarmRoot::loadParams_();
}

bool BeeSwarmRoot::shouldChangeToReaction() {
    return SwarmRoot::shouldChangeToReaction();
}

}  // namespace uking::ai
