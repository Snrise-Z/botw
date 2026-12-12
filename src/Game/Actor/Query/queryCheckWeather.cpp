#include "Game/Actor/Query/queryCheckWeather.h"
#include <evfl/Query.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking::query {

CheckWeather::CheckWeather(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckWeather::~CheckWeather() = default;

// NON_MATCHING: the compiler tail-merges the identical `return 0` paths (the missing world
// manager, the missing weather manager and the default case) into a single block and rewrites
// some jump table entries to reuse the weather value as the boolean argument. The logic is
// identical.
int CheckWeather::doQuery() {
    auto* wm = ksys::world::Manager::instance();
    if (!wm)
        return 0;

    auto* weather_mgr = wm->getWeatherMgr();
    if (!weather_mgr)
        return 0;

    switch (weather_mgr->getWeather()) {
    case ksys::world::WeatherType::Rain:
    case ksys::world::WeatherType::HeavyRain:
    case ksys::world::WeatherType::BlueskyRain:
        return uking::act::callIsRainingOrSnowingOrThunderStorm(true);
    case ksys::world::WeatherType::Snow:
    case ksys::world::WeatherType::HeavySnow:
        return 2;
    case ksys::world::WeatherType::ThunderStorm:
    case ksys::world::WeatherType::ThunderRain:
        return 3;
    default:
        return 0;
    }
}

void CheckWeather::loadParams(const evfl::QueryArg& arg) {}

void CheckWeather::loadParams() {}

}  // namespace uking::query
