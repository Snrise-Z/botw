#include "Game/Actor/Action/actionNPCSellHorse.h"

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::action {

NPCSellHorse::NPCSellHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCSellHorse::~NPCSellHorse() = default;

bool NPCSellHorse::oneShot_() {
    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return false;

    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return false;

    auto& objects = link_data->mObjects;
    auto* buffer = objects.getBufferPtr();
    for (s32 i = 0; i != objects.size(); ++i) {
        auto* obj = buffer[i];
        if (!obj)
            continue;

        auto* actor = obj->tryGetActor(false);
        if (!actor)
            continue;
        if (actor->getProfile() != "Horse")
            continue;

        auto* horse = sead::DynamicCast<uking::act::HorseBase>(actor);
        if (!horse)
            continue;

        if (uking::act::HorseMgr::instance()->isActiveHorse(actor))
            continue;

        const char* name;
        if (!ksys::gdt::Manager::instance()->getParamBypassPerm().get().getStr64(&name,
                                                                                 "Horse_NewName"))
            break;

        if (uking::act::HorseMgr::instance()->registerAndActivateHorse(horse, name, false))
            return true;
    }

    return false;
}

}  // namespace uking::action
