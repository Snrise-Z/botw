#include "Game/Actor/AI/aiSleepBedRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

SleepBedRoot::SleepBedRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SleepBedRoot::~SleepBedRoot() = default;

SleepBedRoot::AttentionBinder::~AttentionBinder() = default;

bool SleepBedRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SleepBedRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("Wait");
}

// NON_MATCHING: pure codegen differences. The original keeps the addresses of mAttentionBinder
// and mEvent in two saved registers across the calls (so it has to save one more register than
// this build) and it copies the MessageType temporary between two stack words, while this build
// recomputes the binder's address and keeps the MessageType in one stack word. The same calls are
// made with the same arguments in the same order.
void SleepBedRoot::calc_() {
    auto* actor = getActor();
    auto* child = getCurrentChild();

    if (mAttentionBinder.mReceived) {
        // The bed starts its "sleep in bed" demo once the player interacts with it.
        ksys::evt::Metadata metadata("Demo007_0", "Demo007_0");
        mEvent.initWithEvent(actor, &metadata);
        ksys::evt::Manager* manager = ksys::evt::Manager::instance();
        actor->sendMessageMaybe(*manager->getMsgTransceiverId(), ksys::MessageType(0x800002),
                                &mEvent, true);

        mAttentionBinder.mReceived = false;
        mAttentionBinder.mLink.reset();
        (&mAttentionBinder)->resetPayload();
    }

    // The root AI does nothing else for this frame; the original still queries whether the child
    // may be changed and discards the result.
    if (child->isFinished() || child->isFailed())
        return;
    child->isChangeable();
}

void SleepBedRoot::leave_() {
    mAttentionBinder.mReceived = false;
    mAttentionBinder.mLink.reset();
    (&mAttentionBinder)->resetPayload();
}

// NON_MATCHING: pure codegen difference. The original masks bit 0 of AttentionBinder::receive()'s
// result in the block that all return paths share; this build masks it right after the call.
// The same bit is tested and the same value is returned either way.
bool SleepBedRoot::handleMessage_(const ksys::Message& message) {
    if (!mAttentionBinder.mReceived && isCurrentChild("Wait"))
        return mAttentionBinder.receive(message) & 1;
    return false;
}

void SleepBedRoot::loadParams_() {}

}  // namespace uking::ai
