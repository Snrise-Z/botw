#include "KingSystem/Event/evtActorBase.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtActionBase.h"
#include "KingSystem/Event/evtActorBinding.h"
#include "KingSystem/Event/evtActorFactory.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtManager.h"

namespace ksys::evt {

ActorBase::ActorBase(const ActorBinding* binding, ActorManager* manager, sead::Heap* heap)
    : mResActor(binding->getRes()), mManager(manager) {
    mName = binding->getActorName();
    mSubName = binding->getActorSubName();
    mHeap = heap;

    if (binding->getActions().size() > 0) {
        mActions.allocBuffer(binding->getActions().size(), heap);
        for (s32 i = 0; i < binding->getActions().size(); ++i) {
            const evfl::ResAction* action = binding->getActions()[i];
            mActions.pushBack(
                Manager::instance()->getActorFactory()->makeAction(action, this, heap));
        }
    }

    if (binding->getQueries().size() > 0) {
        mQueries.allocBuffer(binding->getQueries().size(), heap);
        for (s32 i = 0; i < binding->getQueries().size(); ++i) {
            const evfl::ResQuery* query = binding->getQueries()[i];
            mQueries.pushBack(Manager::instance()->getActorFactory()->makeQuery(query, this, heap));
        }
    }
}

ActorBase::~ActorBase() {}

ActionBase* ActorBase::getActionByName(const evfl::ResAction* action) {
    for (s32 i = 0; i < mActions.size(); ++i) {
        ActionBase* action_base = mActions[i];
        if (action_base->getResAction() == action)
            return action_base;
    }

    return nullptr;
}

bool ActorBase::isSetupComplete() const {
    if (mState >= 9 && mState <= 13)
        return true;

    switch (mState) {
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 27:
        return true;
    default:
        return false;
    }
}

bool ActorBase::isActorRemoved() {
    if (mState == 21)
        mState = 22;
    return true;
}

void ActorBase::prepareActorForEvent() {
    mFlags |= 1;
    applyEventPlacement();
}

void ActorBase::applyEventPlacement() {
    auto* actor = sead::DynamicCast<act::Actor>(mProcLink.getProc(nullptr));
    if (!actor)
        return;

    if (mFlags & (1 << 3)) {
        actor->setMtx(mPlacementMtx, true, true);
        actor->onMtxUpdated();
    }
    if (mManager->getEventResource()->getDemoInfo().isWithTransAnimation())
        actor->setAnimDrivenTransform(&mRootMtx);
}

void ActorBase::sleepActor() {
    if (mState != 9 && mState != 10)
        return;
    if (auto* actor = sead::DynamicCast<act::Actor>(mProcLink.getProc(nullptr)))
        actor->sleep(act::BaseProc::SleepWakeReason::Normal);
}

bool ActorBase::areActionsFinished() const {
    for (s32 i = 0; i < mActions.size(); ++i) {
        if (!mActions[i]->isFinished())
            return false;
    }
    return true;
}

void ActorBase::play() {
    if ((mFlags & 1) == 0)
        return;

    for (s32 i = 0; i < mActions.size(); ++i) {
        ActionBase* action = mActions[i];
        if (mState == 6) {
            updateSetup();
        } else if (mNeedsSetup && !mProcLink.hasProc()) {
            mState = 6;
        }

        action->play();
    }
}

}  // namespace ksys::evt
