#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenDlgRnd3.h"

namespace uking::behavior {

SimpleAtvUnitOpenDlgRnd3::SimpleAtvUnitOpenDlgRnd3(const InitArg& arg)
    : SimpleAtvUnitOpenDlgBase(arg) {}

void SimpleAtvUnitOpenDlgRnd3::leave() {
    SimpleAtvUnitOpenDlgBase::leave();
}

void SimpleAtvUnitOpenDlgRnd3::loadParams() {
    SimpleAtvUnitOpenDlgBase::loadParams();
    getString(&mLabelName2, "labelName2");
    getString(&mLabelName3, "labelName3");
}

const sead::SafeString& SimpleAtvUnitOpenDlgRnd3::getLabelName() {
    switch (mLabelIndex) {
    case 2:
        return mLabelName3;
    case 1:
        return mLabelName2;
    default:
        return mLabelName;
    }
}

s32 SimpleAtvUnitOpenDlgRnd3::getMessageCount() {
    return 3;
}

s32 SimpleAtvUnitOpenDlgRnd3::getMessageMask() {
    return 7;
}

}  // namespace uking::behavior
