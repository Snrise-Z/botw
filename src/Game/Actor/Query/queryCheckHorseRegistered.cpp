#include "Game/Actor/Query/queryCheckHorseRegistered.h"
#include <evfl/Query.h>
#include "Game/Actor/Horse/actHorseMgr.h"

namespace uking::query {

CheckHorseRegistered::CheckHorseRegistered(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckHorseRegistered::~CheckHorseRegistered() = default;

int CheckHorseRegistered::doQuery() {
    return act::HorseMgr::instance()->compactAndCountRegisteredHorses() > 0;
}

void CheckHorseRegistered::loadParams(const evfl::QueryArg& arg) {}

void CheckHorseRegistered::loadParams() {}

}  // namespace uking::query
