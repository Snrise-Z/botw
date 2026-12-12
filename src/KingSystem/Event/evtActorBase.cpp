#include "KingSystem/Event/evtActorBase.h"

#include "KingSystem/Event/evtActionBase.h"
#include "KingSystem/Event/evtActorBinding.h"
#include "KingSystem/Event/evtActorFactory.h"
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
                Manager::instance()->getActorFactory()->createAction(action, this, heap));
        }
    }

    if (binding->getQueries().size() > 0) {
        mQueries.allocBuffer(binding->getQueries().size(), heap);
        for (s32 i = 0; i < binding->getQueries().size(); ++i) {
            const evfl::ResQuery* query = binding->getQueries()[i];
            mQueries.pushBack(
                Manager::instance()->getActorFactory()->createQuery(query, this, heap));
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

void ActorBase::play() {
    if ((mFlags & 1) == 0)
        return;

    for (s32 i = 0; i < mActions.size(); ++i) {
        ActionBase* action = mActions[i];
        if (mState == 6) {
            m4();
        } else if (_1b4 != 0 && !mProcLink.hasProc()) {
            mState = 6;
        }

        action->play();
    }
}

}  // namespace ksys::evt
