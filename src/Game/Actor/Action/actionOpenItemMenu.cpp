#include "Game/Actor/Action/actionOpenItemMenu.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

OpenItemMenu::OpenItemMenu(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OpenItemMenu::~OpenItemMenu() = default;

bool OpenItemMenu::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenItemMenu::loadParams_() {
    getDynamicParam(&mMenuType_d, "MenuType");
}

bool OpenItemMenu::oneShot_() {
    if (mMenuType_d)
        ui::openItemMenu(*mMenuType_d);
    return true;
}

}  // namespace uking::action
