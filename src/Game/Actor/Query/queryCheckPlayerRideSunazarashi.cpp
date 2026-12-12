#include "Game/Actor/Query/queryCheckPlayerRideSunazarashi.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::query {

namespace {

// Per-type names of the sand seals ("sunazarashi") that may be ridden. The table is embedded at
// a fixed offset in a larger file-local static, hence the leading padding.
struct SunazarashiInfo {
    u8 _0[0x148];
    sead::SafeString names[3];
};

SunazarashiInfo sSunazarashiInfo = {
    {},
    {sead::SafeString(""), sead::SafeString("Animal_Sunazarashi_A"),
     sead::SafeString("Animal_SunazarashiSP_A")},
};

}  // namespace

CheckPlayerRideSunazarashi::CheckPlayerRideSunazarashi(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckPlayerRideSunazarashi::~CheckPlayerRideSunazarashi() = default;

// NON_MATCHING: the two boolean results are combined with a conditional select instead of a
// branch; the logic is equivalent.
int CheckPlayerRideSunazarashi::doQuery() {
    bool is_riding_sand_seal;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        is_riding_sand_seal = act::PlayerBase::isRidingSandSeal(accessor);
    }

    if (!act::PlayerInfo::instance() || !is_riding_sand_seal)
        return 0;

    ksys::act::ActorLinkConstDataAccess player_accessor;
    ksys::act::acquireActor(&act::PlayerInfo::instance()->getPlayerLink(), &player_accessor);

    ksys::act::ActorLinkConstDataAccess seal_accessor;
    act::PlayerBase::getSandSealActor(player_accessor, &seal_accessor);
    if (!seal_accessor.hasProc())
        return 0;

    s32 type = *mSunazarashiType;
    type = static_cast<u32>(type) < 3 ? type : 0;

    bool type_matches;
    if (sSunazarashiInfo.names[type].isEmpty())
        type_matches = true;
    else
        type_matches = sSunazarashiInfo.names[type] == seal_accessor.getName();

    bool name_matches;
    if (mSunazarashiName.isEmpty()) {
        name_matches = true;
    } else {
        const char* unique_name = "";
        if (seal_accessor.getMapObject())
            seal_accessor.getMapObject()->getUniqueName(&unique_name);
        name_matches = mSunazarashiName == unique_name;
    }

    if (type_matches)
        return name_matches;

    return 0;
}

void CheckPlayerRideSunazarashi::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "SunazarashiType");
    loadString(arg.param_accessor, "SunazarashiName");
}

void CheckPlayerRideSunazarashi::loadParams() {
    getDynamicParam(&mSunazarashiType, "SunazarashiType");
    getDynamicParam(&mSunazarashiName, "SunazarashiName");
}

}  // namespace uking::query
