#include "Game/Event/eventActor.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "Game/Event/EventMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Event/evtActorBinding.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtMetadata.h"

namespace uking::event {

Actor::Actor(const ksys::evt::ActorBinding* binding, ksys::evt::ActorManager* manager,
             sead::Heap* heap)
    : ksys::evt::Actor(binding, manager, heap) {
    demoFlags() = 0;
}

Actor::~Actor() {
    finalizeTalkActorMaybe();
}

bool Actor::updateSetup() {
    if (!ksys::evt::ActorBase::updateSetup())
        return false;

    if ((demoFlags() & 0x10) == 0 && getActorName() == "GameROMPlayer") {
        if ((demoFlags() & 0x8) == 0) {
            if (EventMgr::instance()->requestCreatePlayerEquipmentForEvent(getResActor()))
                demoFlags() |= 0x8;
        }

        if (EventMgr::instance()->equipCreatedPlayerEquipmentForEvent(getResActor()))
            return false;

        demoFlags() &= ~0x8;
    }

    demoFlags() |= 0x10;
    return true;
}

// NON_MATCHING: the original narrows the load of the demo flags to a byte because only the low
// byte is tested; this build loads the full 32-bit word. The logic is identical.
void Actor::finalizeTalkActorMaybe() {
    ksys::evt::BaseProcLinkForEvent* link = getManager()->getEvent()->getBaseProcLink();
    auto* actor = sead::DynamicCast<ksys::act::Actor>(getProcLink().getProc(nullptr));
    const char* event_type = link->getMetadata().getType().cstr();

    if (!actor)
        return;

    // Only the actors that the "Talk" and "NearActors" events drive are put to sleep again.
    if (sead::SafeString(event_type) != "Talk" && sead::SafeString(event_type) != "NearActors")
        return;

    if (getProcLink() != link->getLink())
        return;

    if (getActorName() == "Self" || getActorName() == "Starter")
        return;

    if (actor->getASList()->getCurrentASName(0, 0).findIndex("Sleep") == -1 &&
        (demoFlags() & 0x4) == 0)
        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::InstEvent);
}

void Actor::wakeUpActor() {
    ksys::evt::ActorBase::wakeUpActor();

    auto* actor = sead::DynamicCast<ksys::act::Actor>(getProcLink().getProc(nullptr));
    if (!actor)
        return;

    auto* ride_info = actor->getRideInfo();
    if (!ride_info)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&ride_info->mRiddenActorLink, &accessor))
        accessor.wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
}

void Actor::prepareActorForEvent() {
    ksys::evt::ActorBase::prepareActorForEvent();

    if (getActorName() == "Current" || getActorName() == "Argument") {
        ksys::evt::BaseProcLinkForEvent* link = getManager()->getEvent()->getBaseProcLink();
        EventMgr* mgr = EventMgr::instance();
        auto* actor = sead::DynamicCast<ksys::act::Actor>(getProcLink().getProc(nullptr));
        mgr->setCookResultItemFromOrderParam(actor, link->getMetadata().getOrderParam());
    } else {
        setupOwnedHorseActors();
    }

    if (EventMgr::instance()->getControlFlags() & 0x2) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(getProcLink().getProc(nullptr));
        if (auto* npc = sead::DynamicCast<uking::act::NPC>(actor))
            npc->mFlags &= ~0x40;
    }
}

}  // namespace uking::event
