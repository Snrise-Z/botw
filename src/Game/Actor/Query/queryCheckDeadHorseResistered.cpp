#include "Game/Actor/Query/queryCheckDeadHorseResistered.h"
#include <evfl/Query.h>
#include "Game/Actor/Horse/actHorseMgr.h"

namespace uking::query {

CheckDeadHorseResistered::CheckDeadHorseResistered(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckDeadHorseResistered::~CheckDeadHorseResistered() = default;

int CheckDeadHorseResistered::doQuery() {
    auto* mgr = uking::act::HorseMgr::instance();
    if (!mgr)
        return false;

    return mgr->compactAndCountDeadHorseEntries() > 0;
}

void CheckDeadHorseResistered::loadParams(const evfl::QueryArg& arg) {}

void CheckDeadHorseResistered::loadParams() {}

}  // namespace uking::query
