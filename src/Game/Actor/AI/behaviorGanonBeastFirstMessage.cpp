#include "Game/Actor/AI/behaviorGanonBeastFirstMessage.h"

namespace uking::behavior {

GanonBeastFirstMessage::GanonBeastFirstMessage(const InitArg& arg) : Behavior(arg) {}

void GanonBeastFirstMessage::loadParams() {
    getS32(&mCloseOption_s, "CloseOption");
    getS32(&mDelayTimer_s, "DelayTimer");
    getS32(&mType_s, "Type");
    getS32(&mInterval_s, "Interval");
    getBool(&mOnce_s, "Once");
    getString(&mMstxtName, "mstxtName");
    getString(&mLabelName, "labelName");
    getString(&mLabelName2, "labelName2");
    getString(&mLabelName3, "labelName3");
    getAITreeVariable(&mGanonBeastVoiceSequenceCount_a, "GanonBeastVoiceSequenceCount");
    getAITreeVariable(&mSimpleDialogUnit_a, "SimpleDialogUnit");
}

}  // namespace uking::behavior
