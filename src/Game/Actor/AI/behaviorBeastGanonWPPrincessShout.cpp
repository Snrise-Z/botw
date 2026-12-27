#include "Game/Actor/AI/behaviorBeastGanonWPPrincessShout.h"

namespace uking::behavior {

BeastGanonWPPrincessShout::BeastGanonWPPrincessShout(const InitArg& arg)
    : SimpleAtvUnitOpenSimpleDialog(arg) {}

void BeastGanonWPPrincessShout::leave() {
    SimpleAtvUnitOpenSimpleDialog::leave();
}

void BeastGanonWPPrincessShout::loadParams() {
    SimpleAtvUnitOpenSimpleDialog::loadParams();
    getS32(&mSingleIdx_s, "SingleIdx");
    getString(&mLabelName2, "labelName2");
    getString(&mLabelName3, "labelName3");
    getString(&mLabelName4, "labelName4");
    getString(&mLabelName5, "labelName5");
    getString(&mLabelName6, "labelName6");
    getString(&mLabelName7, "labelName7");
    getString(&mLabelName8, "labelName8");
    getString(&mLabelName9, "labelName9");
    getString(&mLabelName10, "labelName10");
    getAITreeVariable(&mWeakPointActiveFlag_a, "WeakPointActiveFlag");
}

const sead::SafeString& BeastGanonWPPrincessShout::getLabelName() {
    switch (mLabelIndex) {
    case 1:
        return mLabelName2;
    case 2:
        return mLabelName3;
    case 3:
        return mLabelName4;
    case 4:
        return mLabelName5;
    case 5:
        return mLabelName6;
    case 6:
        return mLabelName7;
    case 7:
        return mLabelName8;
    case 8:
        return mLabelName9;
    case 9:
        return mLabelName10;
    default:
        return mLabelName;
    }
}

}  // namespace uking::behavior
