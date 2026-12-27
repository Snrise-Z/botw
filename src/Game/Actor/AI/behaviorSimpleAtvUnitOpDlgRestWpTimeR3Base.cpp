#include "Game/Actor/AI/behaviorSimpleAtvUnitOpDlgRestWpTimeR3Base.h"

namespace uking::behavior {

SimpleAtvUnitOpDlgRestWpTimeR3Base::SimpleAtvUnitOpDlgRestWpTimeR3Base(const InitArg& arg)
    : Behavior(arg) {}

void SimpleAtvUnitOpDlgRestWpTimeR3Base::enter() {}

void SimpleAtvUnitOpDlgRestWpTimeR3Base::leave() {}

// NON_MATCHING: Clang computes the IsWeakPointAppearMode slot address after the voice sequence
// lookup instead of keeping it in a saved register across the call.
void SimpleAtvUnitOpDlgRestWpTimeR3Base::loadParams() {
    getS32(&mCloseOption_s, "CloseOption");
    getS32(&mTimer_s, "Timer");
    getS32(&mType_s, "Type");
    getS32(&mRestTime_s, "RestTime");
    getString(&mMstxtName, "mstxtName");
    getString(&mLabelName, "labelName");
    getAITreeVariable(&mInBeastGanonVoiceSequence_a, "InBeastGanonVoiceSequence");
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
    getAITreeVariable(&mWeakPointCounter_a, "WeakPointCounter");
    getAITreeVariable(&mSimpleDialogUnit_a, "SimpleDialogUnit");
}

const sead::SafeString& SimpleAtvUnitOpDlgRestWpTimeR3Base::getLabelName() {
    return mLabelName;
}

void SimpleAtvUnitOpDlgRestWpTimeR3Base::selectMessageVariant() {}

}  // namespace uking::behavior
