#include "Game/Actor/AI/aiDoChangeOneTime.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

DoChangeOneTime::DoChangeOneTime(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DoChangeOneTime::~DoChangeOneTime() = default;

bool DoChangeOneTime::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DoChangeOneTime::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    ksys::act::enableAllAttClients(actor);

    if (actor->isWaitRevivalForUsed() || actor->checkBasicSig()) {
        clearAttentionState();
        changeChild("On待機");
    } else {
        clearAttentionState();
        changeChild("Off待機");
    }
}

void DoChangeOneTime::calc_() {
    auto* child = getCurrentChild();
    if (!(child->isChangeable() || child->isFinished() || child->isFailed()))
        return;

    if (!mAttentionBinder.mReceived)
        return;

    auto* binder = &mAttentionBinder;
    if (isCurrentChild("Off待機")) {
        ksys::act::disableAllAttClients(mActor);
        binder->mReceived = false;
        binder->mLink.reset();
        binder->resetPayload();
        changeChild("Off起動");
    } else if (isCurrentChild("On待機")) {
        ksys::act::disableAllAttClients(mActor);
        binder->mReceived = false;
        binder->mLink.reset();
        binder->resetPayload();
        changeChild("On起動");
    }
}

bool DoChangeOneTime::handleMessage_(const ksys::Message& message) {
    return mAttentionBinder.receiveAnyPlayerAttentionMessageMaybe(message);
}

void DoChangeOneTime::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DoChangeOneTime::loadParams_() {}

}  // namespace uking::ai
