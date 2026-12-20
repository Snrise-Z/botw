#include "Game/Actor/AI/aiAwarenessScale.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

AwarenessScale::AwarenessScale(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AwarenessScale::~AwarenessScale() = default;

bool AwarenessScale::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AwarenessScale::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* awareness = getActor()->getAwareness()) {
        mSightScale = awareness->getSensorScale(0);
        mHearingScale = awareness->getSensorScale(1);
        mSenseScale = awareness->getSensorScale(2);
        mWorryScale = awareness->getSensorScale(3);
        awareness->setSensorScale(*mScale_s);
    }

    changeChild("行動", params);
}

void AwarenessScale::calc_() {}

void AwarenessScale::leave_() {
    if (auto* awareness = getActor()->getAwareness()) {
        awareness->setSensorScale(0, mSightScale);
        awareness->setSensorScale(1, mHearingScale);
        awareness->setSensorScale(2, mSenseScale);
        awareness->setSensorScale(3, mWorryScale);
    }
}

bool AwarenessScale::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool AwarenessScale::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool AwarenessScale::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void AwarenessScale::loadParams_() {
    getStaticParam(&mScale_s, "Scale");
}

}  // namespace uking::ai
