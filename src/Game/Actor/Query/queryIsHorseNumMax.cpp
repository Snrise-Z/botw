#include "Game/Actor/Query/queryIsHorseNumMax.h"
#include <evfl/Query.h>
#include "Game/Actor/Horse/actHorseMgr.h"

namespace uking::query {

IsHorseNumMax::IsHorseNumMax(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsHorseNumMax::~IsHorseNumMax() = default;

int IsHorseNumMax::doQuery() {
    return act::HorseMgr::instance()->compactAndCountRegisteredHorses() > 4;
}

void IsHorseNumMax::loadParams(const evfl::QueryArg& arg) {}

void IsHorseNumMax::loadParams() {}

}  // namespace uking::query
