#include "Game/Actor/Query/queryCheckEquipArmorSeriesType.h"

#include <evfl/Query.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actArmorStrings.h"

namespace uking::query {

CheckEquipArmorSeriesType::CheckEquipArmorSeriesType(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckEquipArmorSeriesType::~CheckEquipArmorSeriesType() = default;

// NON_MATCHING: clang materialises the armor mask and lays out the FixedSafeString temporary and
// the accessor in different stack slots; the armor series queries are identical.
int CheckEquipArmorSeriesType::doQuery() {
    s32 mask = *mCheckHead;
    if (*mCheckUpper)
        mask |= 2;
    if (*mCheckLower) {
        mask |= 4;
        // With all three slots checked, the armor must be a full set, either of the Gerudo cloth
        // series or of the requested series type.
        if (mask == 7) {
            if (mCheckType == ksys::act::sArmorStrings.gerudoCloth) {
                ksys::act::ActorLinkConstDataAccess accessor;
                uking::act::PlayerInfo::getPlayerMaybe(&accessor);
                return uking::act::PlayerBase::isFullArmorSeriesSetMaybe(accessor);
            }

            sead::FixedSafeString<64> series_type;
            ksys::act::ActorLinkConstDataAccess accessor;
            uking::act::PlayerInfo::getPlayerMaybe(&accessor);
            uking::act::PlayerBase::getArmorSeriesType(accessor, &series_type);
            return mCheckType == series_type;
        }
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    if (auto* player_info = uking::act::PlayerInfo::instance())
        ksys::act::acquireActor(&player_info->getPlayerLink(), &accessor);

    if (mask & 1) {
        if (!uking::act::PlayerBase::isArmorSeriesInSlotMaybe(accessor, 0, &mCheckType))
            return 0;
    }
    if (mask & 2) {
        if (!uking::act::PlayerBase::isArmorSeriesInSlotMaybe(accessor, 1, &mCheckType))
            return 0;
    }
    if (mask & 4) {
        if (!uking::act::PlayerBase::isArmorSeriesInSlotMaybe(accessor, 2, &mCheckType))
            return 0;
    }

    return 1;
}

void CheckEquipArmorSeriesType::loadParams(const evfl::QueryArg& arg) {
    loadBool(arg.param_accessor, "CheckHead");
    loadBool(arg.param_accessor, "CheckUpper");
    loadBool(arg.param_accessor, "CheckLower");
    loadString(arg.param_accessor, "CheckType");
}

void CheckEquipArmorSeriesType::loadParams() {
    getDynamicParam(&mCheckHead, "CheckHead");
    getDynamicParam(&mCheckUpper, "CheckUpper");
    getDynamicParam(&mCheckLower, "CheckLower");
    getDynamicParam(&mCheckType, "CheckType");
}

}  // namespace uking::query
