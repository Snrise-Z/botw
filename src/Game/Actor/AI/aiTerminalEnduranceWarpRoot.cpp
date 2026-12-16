#include "Game/Actor/AI/aiTerminalEnduranceWarpRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

TerminalEnduranceWarpRoot::TerminalEnduranceWarpRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TerminalEnduranceWarpRoot::~TerminalEnduranceWarpRoot() = default;

bool TerminalEnduranceWarpRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TerminalEnduranceWarpRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::enableAllAttClients(mActor);
    const bool is_on = mActor->checkBasicSig();

    mAttentionBinder.mReceived = false;
    mAttentionBinder.mLink.reset();
    // The original routes this call through the vtable, so call it through a pointer.
    (&mAttentionBinder)->resetPayload();

    if (is_on)
        changeChild("On待機");
    else
        changeChild("Off待機");
}

void TerminalEnduranceWarpRoot::calc_() {
    // The original looks up the current child first even though only the child's changeability
    // and finished state are used afterwards.
    auto* child = getCurrentChild();

    if (isCurrentChild("起動"))
        return;

    if (!child->isChangeable() && !child->isFinished())
        return;

    if (mActor->checkBasicSig()) {
        if (isCurrentChild("On待機")) {
            if (!mAttentionBinder.mReceived)
                return;

            disableAllAttClients(mActor);
            mAttentionBinder.mReceived = false;
            mAttentionBinder.mLink.reset();
            (&mAttentionBinder)->resetPayload();

            changeChild("起動");
        } else if (isCurrentChild("Off待機")) {
            mAttentionBinder.mReceived = false;
            mAttentionBinder.mLink.reset();
            (&mAttentionBinder)->resetPayload();

            changeChild("On待機");
        }
    } else if (isCurrentChild("On待機")) {
        mAttentionBinder.mReceived = false;
        mAttentionBinder.mLink.reset();
        (&mAttentionBinder)->resetPayload();

        changeChild("Off待機");
    }
}

bool TerminalEnduranceWarpRoot::handleMessage_(const ksys::Message& message) {
    return mAttentionBinder.receiveAnyPlayerAttentionMessageMaybe(message);
}

void TerminalEnduranceWarpRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TerminalEnduranceWarpRoot::loadParams_() {}

}  // namespace uking::ai
