#include "Game/Actor/Query/queryCheckTypeOfOwnedHorseForEvent.h"
#include <evfl/Query.h>
#include "Game/Actor/Horse/actHorseMgr.h"

namespace uking::query {

CheckTypeOfOwnedHorseForEvent::CheckTypeOfOwnedHorseForEvent(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckTypeOfOwnedHorseForEvent::~CheckTypeOfOwnedHorseForEvent() = default;

// NON_MATCHING: the animal-type local is frame-pointer-relative instead of stack-pointer-relative.
int CheckTypeOfOwnedHorseForEvent::doQuery() {
    auto* mgr = act::HorseMgr::instance();
    if (mgr != nullptr) {
        s32 animal_type = 0;
        mgr->getOwnedHorseRiddenAnimalType(&animal_type);
        return animal_type == 6;
    }
    return 0;
}

void CheckTypeOfOwnedHorseForEvent::loadParams(const evfl::QueryArg& arg) {}

void CheckTypeOfOwnedHorseForEvent::loadParams() {}

}  // namespace uking::query
