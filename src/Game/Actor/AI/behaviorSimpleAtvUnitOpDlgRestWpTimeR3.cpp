#include "Game/Actor/AI/behaviorSimpleAtvUnitOpDlgRestWpTimeR3.h"

#include <random/seadGlobalRandom.h>

namespace uking::behavior {

SimpleAtvUnitOpDlgRestWpTimeR3::SimpleAtvUnitOpDlgRestWpTimeR3(const InitArg& arg)
    : SimpleAtvUnitOpDlgRestWpTimeR3Base(arg) {}

void SimpleAtvUnitOpDlgRestWpTimeR3::enter() {
    SimpleAtvUnitOpDlgRestWpTimeR3Base::enter();
}

void SimpleAtvUnitOpDlgRestWpTimeR3::leave() {
    SimpleAtvUnitOpDlgRestWpTimeR3Base::leave();
}

void SimpleAtvUnitOpDlgRestWpTimeR3::selectMessageVariant() {
    if (mUsedLabels.isOnAll(0x7))
        mUsedLabels.makeAllZero();

    // Sample the unused labels in order, including a draw for the first candidate.
    u32 candidate = 1;
    for (s32 i = 0; i < 3; ++i) {
        if (mUsedLabels.isOnBit(i))
            continue;
        if (sead::GlobalRandom::instance()->getU32(candidate) == 0)
            mLabelIndex = i;
        ++candidate;
    }
    mUsedLabels.setBit(mLabelIndex);
}

void SimpleAtvUnitOpDlgRestWpTimeR3::loadParams() {
    SimpleAtvUnitOpDlgRestWpTimeR3Base::loadParams();
    getString(&mLabelName3, "labelName3");
    getString(&mLabelName2, "labelName2");
}

const sead::SafeString& SimpleAtvUnitOpDlgRestWpTimeR3::getLabelName() {
    switch (mLabelIndex) {
    case 2:
        return mLabelName3;
    case 1:
        return mLabelName2;
    default:
        return mLabelName;
    }
}

}  // namespace uking::behavior
