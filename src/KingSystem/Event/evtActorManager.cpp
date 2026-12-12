#include "KingSystem/Event/evtActorManager.h"

#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtActorBinding.h"
#include "KingSystem/Event/evtActorBindings.h"
#include "KingSystem/Event/evtActorFactory.h"
#include "KingSystem/Event/evtManager.h"

namespace ksys::evt {

ActorManager::ActorManager(Event* event) : mEvent(event) {
    _50 = sead::Vector2f::zero;
    _48 = sead::Vector2f::zero;
}

ActorManager::~ActorManager() {
    for (s32 i = 0; i < mActors.size(); ++i)
        delete mActors[i];

    mActors.freeBuffer();
}

void ActorManager::allocActors(ActorBindings* bindings, sead::Heap* heap, void* arg) {
    const sead::PtrArray<ActorBinding>& actors = bindings->getBindings();
    if (actors.size() > 0) {
        mActors.allocBuffer(actors.size(), heap);

        for (s32 i = 0; i < actors.size(); ++i) {
            ActorBinding* binding = actors[i];

            ActorFactory* factory = Manager::instance()->getActorFactory();
            Actor* actor = factory->createActor(binding, this, heap);
            actor->init(binding, arg);

            mActors.pushBack(actor);
        }
    }

    mState = 0;
}

void ActorManager::playActors() {
    for (s32 i = 0; i < mActors.size(); ++i)
        mActors[i]->play();
}

Actor* ActorManager::getActorByName(const sead::SafeString& name,
                                    const sead::SafeString& sub_name) const {
    for (s32 i = 0; i < mActors.size(); ++i) {
        Actor* actor = mActors[i];
        if (actor->getActorName() == name && actor->getActorSubName() == sub_name)
            return actor;
    }

    return nullptr;
}

Actor* ActorManager::getActorByName(const sead::SafeString& name,
                                    const sead::SafeString& sub_name) {
    for (s32 i = 0; i < mActors.size(); ++i) {
        Actor* actor = mActors[i];
        if (actor->getActorName() == name && actor->getActorSubName() == sub_name)
            return actor;
    }

    return nullptr;
}

Actor* ActorManager::getActorByPointer(act::BaseProc* proc) const {
    for (s32 i = 0; i < mActors.size(); ++i) {
        Actor* actor = mActors[i];
        if (actor->getProcLink().hasProcById(proc))
            return actor;
    }

    return nullptr;
}

}  // namespace ksys::evt
