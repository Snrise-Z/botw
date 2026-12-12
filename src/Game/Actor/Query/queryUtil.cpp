#include "Game/Actor/Query/queryUtil.h"

#include "Game/Actor/Area/AreaLocationMgr.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::query {

int getBalladOfHeroActiveTiming() {
    if (!uking::StageInfo::isMainField())
        return 0;

    if (!ksys::aoc::Manager::instance()->hasAoc3())
        return 0;

    if (!ksys::gdt::getFlag_Fire_Relic_Finished())
        return 0;
    if (!ksys::gdt::getFlag_Wind_Relic_Finished())
        return 0;
    if (!ksys::gdt::getFlag_Electric_Relic_Finished())
        return 0;
    if (!ksys::gdt::getFlag_Water_Relic_Finished())
        return 0;
    if (ksys::gdt::getFlag_BalladOfHeroes_Activated())
        return 0;
    if (ksys::gdt::getFlag_IsPlayed_Demo146_0())
        return 0;

    if (uking::AreaLocationMgr::instance()->mCurrentLocationName == "StartPoint")
        return 2;
    return 1;
}

int doCheckEquipItemType(ksys::act::InfoData* info, const sead::SafeString& profile) {
    if (profile == "WeaponSmallSword" || profile == "WeaponLargeSword" || profile == "WeaponSpear")
        return 0;
    if (profile == "WeaponShield")
        return 1;
    if (profile == "WeaponBow")
        return 2;
    if (profile.findIndex("Armor") != -1)
        return 3;
    if (profile == "Bullet")
        return 5;
    return 4;
}

bool testProfileIncludingSameGroupActor(ksys::act::Actor* actor, ProfilePredicate pred) {
    if (!actor)
        return false;

    if (pred(actor->getProfile()))
        return true;

    sead::FixedSafeString<64> name;
    if (!ksys::act::getSameGroupActorName(&name, actor))
        return false;

    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    const char* profile = nullptr;
    info->getActorProfile(&profile, name.cstr());
    if (!profile)
        return false;

    return pred(sead::SafeString(profile));
}

bool hasTagIncludingSameGroupActor(ksys::act::Actor* actor, const sead::SafeString& tag) {
    if (!actor)
        return false;

    if (ksys::act::hasTag(actor, tag))
        return true;

    sead::FixedSafeString<64> name;
    if (!ksys::act::getSameGroupActorName(&name, actor->getName()))
        return false;

    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    const char* profile = nullptr;
    info->getActorProfile(&profile, name.cstr());
    if (!profile)
        return false;

    return ksys::act::hasTag(sead::SafeString(profile), tag);
}

}  // namespace uking::query
