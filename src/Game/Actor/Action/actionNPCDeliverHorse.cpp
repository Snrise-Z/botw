#include "Game/Actor/Action/actionNPCDeliverHorse.h"

#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

NPCDeliverHorse::NPCDeliverHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCDeliverHorse::~NPCDeliverHorse() = default;

// NON_MATCHING: the compiler reuses a single stack slot for the temporary strings and for the
// anchor position, so the frame is 16 bytes smaller and the stack offsets differ; every call,
// operand and result matches.
bool NPCDeliverHorse::oneShot_() {
    s32 horse_index = 0;
    auto* gdm = ksys::gdt::Manager::instance();
    const bool found = gdm->getParam().get().getS32(&horse_index, "Horse_SelectedIndex");
    if (horse_index < 0 || !found)
        return false;

    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return false;

    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return false;

    auto* anchor = link_data->findObjectByName("HorsePlacmentAnchor");
    if (!anchor)
        return false;

    const sead::Vector3f pos = anchor->getTranslate();
    uking::act::HorseMgr::instance()->spawnRegisteredHorse(
        ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), horse_index, pos, mActor, false);
    return true;
}

}  // namespace uking::action
