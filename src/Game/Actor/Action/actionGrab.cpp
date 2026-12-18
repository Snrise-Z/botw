#include "Game/Actor/Action/actionGrab.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

Grab::Grab(const InitArg& arg) : StopBase(arg) {}

bool Grab::init_(sead::Heap* heap) {
    return StopBase::init_(heap);
}

void Grab::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
    playGrabAS();
}

void Grab::leave_() {
    StopBase::leave_();
}

void Grab::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mGrabIdx_s, "GrabIdx");
    getStaticParam(&mCheckRadius_s, "CheckRadius");
    getStaticParam(&mCheckSpeed_s, "CheckSpeed");
    getStaticParam(&mAttOffset_s, "AttOffset");
}

void Grab::calc_() {
    StopBase::calc_();

    if (isGrabTiming()) {
        auto* child = getActor()->getConnectedCalcChild();
        if (sead::DynamicCast<ksys::act::Actor>(child)) {
            if (canGrabTarget())
                uking::ai::attachGrabbedActor(getActor(), child, *mGrabIdx_s);
            else
                getActor()->resetConnectedCalcChild(false);
        } else {
            // The original resets the connected calc child in both failure paths.
            getActor()->resetConnectedCalcChild(false);
        }
    }

    if (!isFinishedAS(0, 0))
        return;

    if (!getActor()->getConnectedCalcChild()) {
        setFailed();
        return;
    }

    auto* child = getActor()->getConnectedCalcChild();
    if (sead::DynamicCast<ksys::act::Actor>(child))
        uking::ai::setCarriedStateHeldMaybe(child);

    setFinished();
}

void Grab::playGrabAS() {
    playAS("Grab", false, 0, 0, -1.0f);
}

bool Grab::isGrabTiming() {
    return getActor()->getASList()->invokeSequenceCallback(0x45, nullptr, 0, 0,
                                                           &ksys::as::isEntryState1, 0, true);
}

}  // namespace uking::action
