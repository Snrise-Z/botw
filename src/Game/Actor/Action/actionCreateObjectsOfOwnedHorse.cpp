#include "Game/Actor/Action/actionCreateObjectsOfOwnedHorse.h"

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

CreateObjectsOfOwnedHorse::CreateObjectsOfOwnedHorse(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

CreateObjectsOfOwnedHorse::~CreateObjectsOfOwnedHorse() = default;

bool CreateObjectsOfOwnedHorse::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void CreateObjectsOfOwnedHorse::enter_(ksys::act::ai::InlineParamPack* params) {
    act::HorseMgr* horse_mgr = act::HorseMgr::instance();
    if (!horse_mgr || !horse_mgr->getOwnedHorseLink().hasProc()) {
        setFailed();
        return;
    }

    bool created = false;
    if (!mHorseManeActorName_d.isEmpty()) {
        horse_mgr->setOwnedHorseMane(mHorseManeActorName_d,
                                     ksys::act::ActorHeapUtil::instance()->getBaseProcHeap());
        created = true;
    }
    if (!mHorseReinsActorName_d.isEmpty()) {
        horse_mgr->setOwnedHorseReins(mHorseReinsActorName_d,
                                      ksys::act::ActorHeapUtil::instance()->getBaseProcHeap());
        created = true;
    }
    if (!mHorseSaddleActorName_d.isEmpty()) {
        horse_mgr->setOwnedHorseSaddle(mHorseSaddleActorName_d,
                                       ksys::act::ActorHeapUtil::instance()->getBaseProcHeap());
        return;
    }

    if (!created)
        setFailed();
}

void CreateObjectsOfOwnedHorse::leave_() {
    act::HorseMgr* horse_mgr = act::HorseMgr::instance();
    if (horse_mgr)
        horse_mgr->markOwnedHorseEquipmentChanged();
}

void CreateObjectsOfOwnedHorse::loadParams_() {
    getDynamicParam(&mHorseReinsActorName_d, "HorseReinsActorName");
    getDynamicParam(&mHorseSaddleActorName_d, "HorseSaddleActorName");
    getDynamicParam(&mHorseManeActorName_d, "HorseManeActorName");
}

void CreateObjectsOfOwnedHorse::calc_() {
    if (isFinished() || isFailed())
        return;

    act::HorseMgr* horse_mgr = act::HorseMgr::instance();
    if (!horse_mgr) {
        setFailed();
        return;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&horse_mgr->getOwnedHorseLink(), &accessor)) {
        setFailed();
        return;
    }

    if (!act::HorseBase::isCreatingEquipmentMaybe(accessor))
        setFinished();
}

}  // namespace uking::action
