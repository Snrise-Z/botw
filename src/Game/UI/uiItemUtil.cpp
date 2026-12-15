#include "Game/UI/uiUtils.h"

#include "Game/Actor/actWeapon.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking::ui {

bool isOneHitObliteratorActorName(const sead::SafeString& name) {
    if (name.isEmpty())
        return false;

    return name == "Weapon_Sword_502";
}

int getItemGeneralLife(const char* name) {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return 0;

    al::ByamlIter iter;
    if (!info->getActorIter(&iter, name, false))
        return 0;

    int life = ksys::act::getGeneralLife(iter);

    const char* profile = "Dummy";
    if (!iter.tryGetStringByKey(&profile, "profile"))
        return life;

    if (uking::act::getWeaponTypeId(profile) != -1 &&
        !info->hasTag(iter, ksys::act::tags::CanPullOutGiantObject)) {
        life *= uking::act::WeaponModifierInfo::getLifeMultiplier();
    }

    return life;
}

void addItemForDebug(const sead::SafeString& name, int value) {
    if (name.isEmpty())
        return;

    auto* mgr = PauseMenuDataMgr::instance();
    const auto type = PauseMenuDataMgr::getType(name, nullptr);
    if (type == PouchItemType::Arrow) {
        for (s32 i = 0; i < value; ++i)
            mgr->addNonDefaultItem(name, 1, nullptr);
    } else if (type <= PouchItemType::Shield) {
        for (s32 i = 0; i < value; ++i) {
            const int life =
                ksys::act::getGeneralLife(ksys::act::InfoData::instance(), name.cstr());
            mgr->addNonDefaultItem(name, life, nullptr);
        }
    } else if (type <= PouchItemType::ArmorLower) {
        for (s32 i = 0; i < value; ++i)
            mgr->addNonDefaultItem(name, -1, nullptr);
    } else {
        mgr->addNonDefaultItem(name, value, nullptr);
    }

    ksys::gdt::Manager::instance()->onChangedByDebug();
}

}  // namespace uking::ui
