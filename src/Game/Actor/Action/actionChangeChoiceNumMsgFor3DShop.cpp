#include "Game/Actor/Action/actionChangeChoiceNumMsgFor3DShop.h"

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/UI.h"

namespace uking::action {

ChangeChoiceNumMsgFor3DShop::ChangeChoiceNumMsgFor3DShop(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ChangeChoiceNumMsgFor3DShop::~ChangeChoiceNumMsgFor3DShop() = default;

bool ChangeChoiceNumMsgFor3DShop::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ChangeChoiceNumMsgFor3DShop::loadParams_() {}

bool ChangeChoiceNumMsgFor3DShop::oneShot_() {
    const s32 num = ksys::gdt::getFlag_Shop_PlacedItemStockNum();
    if (auto* ui = ksys::ui::UI::instance())
        ui->setPlacedItemStockNum(num > 1, num);
    return true;
}

}  // namespace uking::action
