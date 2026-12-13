#include "Game/Actor/Query/queryIsHorseFamiliarityPassedAlready.h"
#include <evfl/Query.h>
#include "Game/Actor/Horse/actHorseMgr.h"

namespace uking::query {

IsHorseFamiliarityPassedAlready::IsHorseFamiliarityPassedAlready(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

IsHorseFamiliarityPassedAlready::~IsHorseFamiliarityPassedAlready() = default;

int IsHorseFamiliarityPassedAlready::doQuery() {
    auto* mgr = act::HorseMgr::instance();
    if (!mgr)
        return 0;

    return mgr->isFamiliarityChecked();
}

void IsHorseFamiliarityPassedAlready::loadParams(const evfl::QueryArg& arg) {}

void IsHorseFamiliarityPassedAlready::loadParams() {}

}  // namespace uking::query
