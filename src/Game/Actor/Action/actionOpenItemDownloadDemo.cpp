#include "Game/Actor/Action/actionOpenItemDownloadDemo.h"

#include <container/seadSafeArray.h>
#include "Game/UI/uiUtils.h"

namespace uking::action {

// Maps the action's "ItemType" parameter to the item download demo screen type.
static sead::SafeArray<s32, 6> sItemDownloadDemoTypes = {0, 2, 3, 4, 5, 6};

OpenItemDownloadDemo::OpenItemDownloadDemo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OpenItemDownloadDemo::~OpenItemDownloadDemo() = default;

bool OpenItemDownloadDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenItemDownloadDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsDownloadDemoOpen = false;
}

void OpenItemDownloadDemo::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenItemDownloadDemo::loadParams_() {
    getDynamicParam(&mItemType_d, "ItemType");
    getDynamicParam(&mIsEquip_d, "IsEquip");
    getDynamicParam(&mIsPowerUp_d, "IsPowerUp");
    getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose");
}

// NON_MATCHING: the item type bounds check is canonicalised as ">= 6" rather than "> 5", and
// the safe array element address is folded into the load instead of being selected by the clamp;
// the checks and side effects are identical.
void OpenItemDownloadDemo::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mIsDownloadDemoOpen) {
        if (!ui::isItemDownloadDemoReadyMaybe())
            return;
        setFinished();
        mFlags.set(Flag::Changeable);
        return;
    }

    if (static_cast<u32>(*mItemType_d) > 5) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    ui::createAndLoadScreenIfNeededImpl(0x1f, nullptr);
    const s32 download_demo_type = sItemDownloadDemoTypes[*mItemType_d];
    if (ui::openItemDownloadDemo(download_demo_type, *mIsEquip_d, *mIsPowerUp_d, *mIsPlayerClose_d,
                                 false)) {
        mIsDownloadDemoOpen = true;
        return;
    }

    setFailed();
    mFlags.set(Flag::Changeable);
}

}  // namespace uking::action
