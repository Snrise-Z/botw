#include "Game/Actor/Action/actionCallOvserveActorTag.h"

#include <prim/seadScopedLock.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

CallOvserveActorTag::CallOvserveActorTag(const InitArg& arg)
    : AreaObserveActorAction(arg), mMessageSender(&getActor()->getMessageTransceiver()) {}

CallOvserveActorTag::~CallOvserveActorTag() = default;

bool CallOvserveActorTag::init_(sead::Heap* heap) {
    return AreaObserveActorAction::init_(heap);
}

void CallOvserveActorTag::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaObserveActorAction::enter_(params);
}

void CallOvserveActorTag::leave_() {
    AreaObserveActorAction::leave_();
}

void CallOvserveActorTag::calc_() {
    AreaObserveActorAction::calc_();
}

bool CallOvserveActorTag::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor->hasProc())
        return false;

    if (isObserveTarget(accessor)) {
        auto* actor = getActor();
        {
            sead::ScopedLock<uking::act::SpinLock> lock(&mMessageSender.mTargetLink.mLock);
            mMessageSender.mTargetLink.mLink.acquire(actor, false);
        }
        mMessageSender.sendMessage(*accessor->getMessageTransceiverId(), true);
    }

    return AreaActorObserve::observeActor(accessor);
}

}  // namespace uking::action
