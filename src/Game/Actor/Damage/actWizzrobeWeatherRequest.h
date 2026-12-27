#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// A pending or active request to start the Wizzrobe weather magic on an actor. Stored in
/// DamageInfoMgr.
struct WizzrobeWeatherRequest {
    /// 0 = inactive, 1 = pending, 2 = active.
    s32 mState = 0;  // 0x00
    /// The climate of the summoned weather (a MagicWeatherType value).
    s32 mMagicWeatherType = 0;           // 0x04
    ksys::act::BaseProcLink mActorLink;  // 0x08
    u8 _18[0xd8 - 0x18];                 // 0x18
};
KSYS_CHECK_SIZE_NX150(WizzrobeWeatherRequest, 0xd8);

bool canCurrentClimateHaveWizzrobeWeather(WizzrobeWeatherRequest* request, s32 magic_weather_type);
void clearWizzrobeWeatherRequestForActor(WizzrobeWeatherRequest* request, ksys::act::Actor* actor);

/// Returns whether the weather magic requested by @a request is active for @a actor.
bool isWizzrobeWeatherActiveForActor(WizzrobeWeatherRequest* request, ksys::act::Actor* actor);

}  // namespace uking::act
