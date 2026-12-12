#include "Game/Actor/Query/queryCheckEquipItemType.h"
#include <evfl/Query.h>
#include "Game/Actor/Query/queryUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"

namespace uking::query {

CheckEquipItemType::CheckEquipItemType(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckEquipItemType::~CheckEquipItemType() = default;

// NON_MATCHING: codegen only — the unused first argument of doCheckEquipItemType is materialized
// differently, which adds a few instructions; the rest of the function is identical.
int CheckEquipItemType::doQuery() {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return 4;

    const char* profile = nullptr;

    if (mCheckTargetActorName.isEmpty()) {
        auto* actor = mActor;
        const int type = doCheckEquipItemType(info, actor->getProfile());
        if (type != 4)
            return type;

        sead::FixedSafeString<64> name;
        if (!ksys::act::getSameGroupActorName(&name, actor))
            return 4;

        info->getActorProfile(&profile, name.cstr());
        if (!profile)
            return 4;

        return doCheckEquipItemType(info, sead::SafeString(profile));
    }

    info->getActorProfile(&profile, mCheckTargetActorName.cstr());
    if (profile) {
        const int type = doCheckEquipItemType(info, sead::SafeString(profile));
        if (type != 4)
            return type;
    }

    sead::FixedSafeString<64> name;
    if (!ksys::act::getSameGroupActorName(&name, mCheckTargetActorName))
        return 4;

    info->getActorProfile(&profile, name.cstr());
    if (!profile)
        return 4;

    return doCheckEquipItemType(info, sead::SafeString(profile));
}

void CheckEquipItemType::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "CheckTargetActorName");
}

void CheckEquipItemType::loadParams() {
    getDynamicParam(&mCheckTargetActorName, "CheckTargetActorName");
}

}  // namespace uking::query
