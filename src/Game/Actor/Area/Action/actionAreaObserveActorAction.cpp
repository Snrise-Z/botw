#include "Game/Actor/Area/Action/actionAreaObserveActorAction.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

AreaObserveActorAction::AreaObserveActorAction(const InitArg& arg) : AreaActorObserve(arg) {}

// The SafeString members are destroyed explicitly so that the class vtable is materialised
// before the base destructor runs, matching the original; their destructors are no-ops.
AreaObserveActorAction::~AreaObserveActorAction() {
    mActorName_m.~SafeStringBase();
    mTargetUniqueName_m.~SafeStringBase();
}

void AreaObserveActorAction::applyParams() {
    if (mActor)
        mActor->setFlag(ksys::act::Actor::ActorFlag::IsExcludedFromEvents, *mForceCalcInEvent_m);
}

void AreaObserveActorAction::loadMapUnitParams() {
    getMapUnitParam(&mActorName_m, "ActorName");
    getMapUnitParam(&mTargetUniqueName_m, "TargetUniqueName");
    getMapUnitParam(&mForceCalcInEvent_m, "ForceCalcInEvent");
    getMapUnitParam(&mIsMagneGrabbed_m, "IsMagneGrabbed");
    getMapUnitParam(&mIsStopFromStopTimer_m, "IsStopFromStopTimer");

    if (mActor)
        mActor->setFlag(ksys::act::Actor::ActorFlag::IsExcludedFromEvents, *mForceCalcInEvent_m);
}

bool AreaObserveActorAction::isObserveTarget(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor->hasProc())
        return false;

    if (accessor->getName() != mActorName_m)
        return false;

    if (*mIsMagneGrabbed_m == 1) {
        if (!accessor->isMagneGrabbed())
            return false;
    } else if (*mIsMagneGrabbed_m == 2) {
        if (accessor->isMagneGrabbed())
            return false;
    }

    if (*mIsStopFromStopTimer_m == 1) {
        if (!accessor->isStopFromStopTimer())
            return false;
    } else if (*mIsStopFromStopTimer_m == 2) {
        if (accessor->isStopFromStopTimer())
            return false;
    }

    if (mTargetUniqueName_m.isEmpty())
        return true;

    const char* unique_name = accessor->getUniqueName();
    if (!unique_name)
        return false;

    return mTargetUniqueName_m == unique_name;
}

}  // namespace uking::action
