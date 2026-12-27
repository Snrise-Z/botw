#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenSimpleDialog.h"

namespace uking::behavior {

SimpleAtvUnitOpenSimpleDialog::SimpleAtvUnitOpenSimpleDialog(const InitArg& arg) : Behavior(arg) {}

void SimpleAtvUnitOpenSimpleDialog::leave() {}

void SimpleAtvUnitOpenSimpleDialog::loadParams() {
    getS32(&mCloseOption_s, "CloseOption");
    getS32(&mTimer_s, "Timer");
    getS32(&mDelayTimer_s, "DelayTimer");
    getS32(&mType_s, "Type");
    getBool(&mOnce_s, "Once");
    getString(&mMstxtName, "mstxtName");
    getString(&mLabelName, "labelName");
    getAITreeVariable(&mSimpleDialogUnitVar, "SimpleDialogUnit");
}

const sead::SafeString& SimpleAtvUnitOpenSimpleDialog::getLabelName() {
    return mLabelName;
}

bool SimpleAtvUnitOpenSimpleDialog::shouldSuppressDialog() {
    return false;
}

}  // namespace uking::behavior
