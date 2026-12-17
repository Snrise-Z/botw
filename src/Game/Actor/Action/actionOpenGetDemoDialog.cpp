#include "Game/Actor/Action/actionOpenGetDemoDialog.h"

#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/UI.h"

namespace uking::action {

OpenGetDemoDialog::OpenGetDemoDialog(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OpenGetDemoDialog::~OpenGetDemoDialog() = default;

bool OpenGetDemoDialog::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenGetDemoDialog::enter_(ksys::act::ai::InlineParamPack* params) {
    mGetDemoWaitingForClose = false;
    mGetDemoShown = false;
}

void OpenGetDemoDialog::leave_() {
    if (!ksys::ui::UI::instance()->isGetDemoOpen())
        return;

    ksys::ui::UI::instance()->closeGetDemo();
}

void OpenGetDemoDialog::loadParams_() {
    getDynamicParam(&mIsInvalidOpenPouch_d, "IsInvalidOpenPouch");
    getDynamicParam(&mUseLastTryGetItemName_d, "UseLastTryGetItemName");
    getDynamicParam(&mEnableMultiGet_d, "EnableMultiGet");
    getDynamicParam(&mTargetActorName_d, "TargetActorName");
}

void OpenGetDemoDialog::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mGetDemoWaitingForClose) {
        if (ksys::ui::UI::instance()->isGetDemoOpen())
            return;
        setFinished();
        mFlags.set(Flag::Changeable);
        return;
    }

    if (mGetDemoShown) {
        mGetDemoWaitingForClose = ksys::ui::UI::instance()->isGetDemoOpen();
        return;
    }

    if (ksys::ui::UI::instance()->isGetDemoOpen()) {
        ksys::ui::UI::instance()->closeGetDemo();
        return;
    }

    if (*mIsInvalidOpenPouch_d)
        ui::setGetDemoInvalidOpenPouchMaybe();

    if (*mUseLastTryGetItemName_d) {
        auto* mgr = ui::PauseMenuDataMgr::instance();
        if (mgr) {
            const auto* item = mgr->getLastAddedItem();
            if (item->isInInventory()) {
                if (item->getType() == ui::PouchItemType::Food && *mEnableMultiGet_d &&
                    ksys::gdt::getFlag_GiveItemNumber(false) >= 2) {
                    sead::FixedSafeString<64> name;
                    name.format("%s_00", item->getName().cstr());
                    ksys::ui::UI::instance()->openGetDemoMessage(name);
                } else {
                    ksys::ui::UI::instance()->openGetDemoMessage(item->getName());
                }
            } else {
                ksys::ui::UI::instance()->openGetDemoMessage(mTargetActorName_d);
            }
        } else {
            ksys::ui::UI::instance()->openGetDemoMessage(mTargetActorName_d);
        }
    } else {
        ksys::ui::UI::instance()->openGetDemoMessage(mTargetActorName_d);
    }

    mGetDemoShown = true;
}

}  // namespace uking::action
