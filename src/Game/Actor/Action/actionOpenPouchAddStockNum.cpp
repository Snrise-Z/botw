#include "Game/Actor/Action/actionOpenPouchAddStockNum.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

OpenPouchAddStockNum::OpenPouchAddStockNum(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OpenPouchAddStockNum::~OpenPouchAddStockNum() = default;

bool OpenPouchAddStockNum::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenPouchAddStockNum::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsPauseMenuOpened = false;
    mIsOpenRequested = false;
}

void OpenPouchAddStockNum::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenPouchAddStockNum::loadParams_() {
    getDynamicParam(&mType_d, "Type");
}

void OpenPouchAddStockNum::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mIsOpenRequested) {
        if (!ui::isPauseMenuScreenNotClosed())
            return;
        mIsPauseMenuOpened = true;
        mIsOpenRequested = false;
        return;
    }

    if (mIsPauseMenuOpened) {
        if (!ui::canOpenPouchAddStockNum())
            return;
        setFinished();
        mFlags.set(Flag::Changeable);
        return;
    }

    const s32 type = *mType_d;
    ui::openPouchAddStockNum(type == 1 ? 1 : (type == 2 ? 2 : 0));
    mIsOpenRequested = true;
}

}  // namespace uking::action
