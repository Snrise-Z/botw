#include "Game/Actor/AI/behaviorAwnHearingParamChange.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

AwnHearingParamChange::AwnHearingParamChange(const InitArg& arg) : Behavior(arg) {}

bool AwnHearingParamChange::init_(sead::Heap* heap) {
    return true;
}

void AwnHearingParamChange::enter() {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return;

    if (auto* sensor = awareness->mHearingSensor)
        sensor->getUnscaledParam(&mOriginalParam);
    auto param = mOriginalParam;
    if (*mNoticeRatio >= 0.0f)
        param.mNoticeRatio = *mNoticeRatio;
    if (*mWarnRatio >= 0.0f)
        param.mWarnRatio = *mWarnRatio;
    awareness->setSensorParam(&param, 1);
}

void AwnHearingParamChange::calc() {}

void AwnHearingParamChange::leave() {
    if (auto* awareness = mActor->getAwareness())
        awareness->setSensorParam(&mOriginalParam, 1);
}

void AwnHearingParamChange::loadParams() {
    getF32(&mNoticeRatio, "NoticeRatio");
    getF32(&mWarnRatio, "WarnRatio");
}

}  // namespace uking::behavior
