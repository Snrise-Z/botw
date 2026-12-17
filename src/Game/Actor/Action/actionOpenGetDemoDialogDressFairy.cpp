#include "Game/Actor/Action/actionOpenGetDemoDialogDressFairy.h"

#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/UI.h"

namespace uking::action {

OpenGetDemoDialogDressFairy::OpenGetDemoDialogDressFairy(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

OpenGetDemoDialogDressFairy::~OpenGetDemoDialogDressFairy() = default;

bool OpenGetDemoDialogDressFairy::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenGetDemoDialogDressFairy::enter_(ksys::act::ai::InlineParamPack* params) {
    mGetDemoWaitingForClose = false;
}

void OpenGetDemoDialogDressFairy::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenGetDemoDialogDressFairy::loadParams_() {}

void OpenGetDemoDialogDressFairy::calc_() {
    if (isFinished() || isFailed())
        return;

    if (!ksys::ui::UI::instance()) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    if (mGetDemoWaitingForClose) {
        if (ksys::ui::UI::instance()->isGetDemoOpen())
            return;
        setFinished();
        mFlags.set(Flag::Changeable);
        return;
    }

    auto* mgr = ui::PauseMenuDataMgr::instance();
    if (!mgr)
        return;

    const auto* item = mgr->getLastAddedItem();
    if (!item->isInInventory()) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    ksys::ui::UI::instance()->openGetDemoMessage(item->getName());

    const char* name;
    ksys::gdt::getFlag_Shop_SelectItemName(&name, false);
    if (name) {
        sead::SafeString get_name(name);
        ui::setMessageGetNameString(get_name);
    }

    mGetDemoWaitingForClose = true;
}

}  // namespace uking::action
