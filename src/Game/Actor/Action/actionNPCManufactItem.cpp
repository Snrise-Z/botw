#include "Game/Actor/Action/actionNPCManufactItem.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCManufactItem::NPCManufactItem(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCManufactItem::~NPCManufactItem() = default;

bool NPCManufactItem::oneShot_() {
    const char* item_name;
    ksys::gdt::getFlag_PlacedItemName(&item_name, false);
    uking::ui::npcManufactItem(item_name);
    ksys::gdt::resetFlag_PlacedItemName(false);
    return true;
}

}  // namespace uking::action
