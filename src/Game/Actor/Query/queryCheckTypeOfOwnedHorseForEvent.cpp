#include "Game/Actor/Query/queryCheckTypeOfOwnedHorseForEvent.h"
#include <evfl/Query.h>
#include "Game/Actor/Horse/actHorseMgr.h"

namespace uking::query {

CheckTypeOfOwnedHorseForEvent::CheckTypeOfOwnedHorseForEvent(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckTypeOfOwnedHorseForEvent::~CheckTypeOfOwnedHorseForEvent() = default;

int CheckTypeOfOwnedHorseForEvent::doQuery() {
    auto* mgr = act::HorseMgr::instance();
    if (!mgr)
        return 0;

    // The original stores the animal type in an 8-byte aligned stack slot.
    alignas(8) s32 animal_type = 0;
    mgr->getOwnedHorseRiddenAnimalType(&animal_type);
    return animal_type == 6;
}

void CheckTypeOfOwnedHorseForEvent::loadParams(const evfl::QueryArg& arg) {}

void CheckTypeOfOwnedHorseForEvent::loadParams() {}

}  // namespace uking::query
