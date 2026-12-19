#include "Game/Actor/Action/actionPlaceIgniteActorASController.h"

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::action {

PlaceIgniteActorASController::PlaceIgniteActorASController(ksys::act::ai::ActionBase* owner)
    : ASController(owner) {}

PlaceIgniteActorASController::~PlaceIgniteActorASController() {
    if (mMemoryPartsName_s.isEmpty())
        return;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mOwner->getActor()))
        ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), mMemoryPartsName_s);
}

bool PlaceIgniteActorASController::init(sead::Heap* heap) {
    if (!mMemoryPartsName_s.isEmpty()) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mOwner->getActor()))
            ksys::act::addActorPartsActorRef(enemy->getPartsActorList(), mMemoryPartsName_s, heap);
    }

    return true;
}

void PlaceIgniteActorASController::calc() {
    auto* actor = mOwner->getActor();
    if (actor->getASList()->invokeSequenceCallback(0x47, nullptr, 0, 0,
                                                   &ksys::as::getASEventForFirstSlot, 0, true)) {
        placeAndAttachCreatedActor(this, *mIgniteHandle_d);
    }
}

}  // namespace uking::action
