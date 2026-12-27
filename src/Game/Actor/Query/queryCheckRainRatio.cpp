#include "Game/Actor/Query/queryCheckRainRatio.h"
#include <evfl/Query.h>
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking::query {

CheckRainRatio::CheckRainRatio(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckRainRatio::~CheckRainRatio() = default;

int CheckRainRatio::doQuery() {
    auto* world = ksys::world::Manager::instance();
    if (!world)
        return 0;

    auto* weather = world->getWeatherMgr();
    if (!weather)
        return 0;

    return weather->mEffectValue0 >= *mRainRatio;
}

void CheckRainRatio::loadParams(const evfl::QueryArg& arg) {
    loadFloat(arg.param_accessor, "RainRatio");
}

void CheckRainRatio::loadParams() {
    getDynamicParam(&mRainRatio, "RainRatio");
}

}  // namespace uking::query
