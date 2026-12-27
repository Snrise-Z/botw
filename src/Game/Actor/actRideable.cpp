#include "Game/Actor/actRideable.h"

#include <new>
#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::act {

namespace {

constexpr u32 cRiderTypeMask = 0xff;
constexpr u32 cMountBlocked = 0x200;

// Retry after unrelated flag changes, but never overwrite a competing rider transition.
bool tryChangeRideState(sead::Atomic<u32>& state, u32 expected, u32 desired, u32 mask) {
    u32 observed;
    while (!state.compareExchange(expected, desired, &observed)) {
        if ((observed ^ expected) & mask)
            return false;
        expected = observed;
    }
    return true;
}

}  // namespace

bool RideableBase::isRequestedASAnyOf(const char* name, ...) {
    va_list args;
    va_start(args, name);
    const bool requested = mASController.isRequestedASAnyOf(name, args);
    va_end(args);
    return requested;
}

void Rideable::emitHorseSootheXLink() {
    ksys::xlink::xlinkSearchAndEmit(mActor, "Attached", ksys::xlink::SearchType::Both, nullptr);
    ksys::xlink::xlinkSearchAndEmit(mActor, "mc_HorseSoothe", ksys::xlink::SearchType::Both,
                                    nullptr);
}

Rideable::ProcLink* Rideable::ProcLink::make(sead::Heap* heap) {
    return new (heap, std::nothrow) ProcLink;
}

Rideable::ProcLink::ProcLink() = default;

Rideable::ProcLink::~ProcLink() = default;

ksys::act::Actor* Rideable::ProcLink::getRiderActor() const {
    return sead::DynamicCast<ksys::act::Actor>(mRider.getProc(nullptr, nullptr));
}

ksys::act::Actor* Rideable::ProcLink::getRiderActorForOwner() const {
    return sead::DynamicCast<ksys::act::Actor>(mRider.getProc(nullptr, mActor));
}

void Rideable::ProcLink::setRider(ksys::act::Actor* rider) {
    if (rider)
        mRider.acquire(rider, false);
    else
        mRider.reset();
}

// NON_MATCHING: This build keeps the request and previous rider type in registers rather than
// spilling them, and folds the repeated zero checks outside the two compare-exchange loops.
bool Rideable::ProcLink::setRideState(u64 state) {
    const u32 requested = u32(state);
    const u32 current = mRideState;
    const u32 previous = current & cRiderTypeMask;
    if (previous == 0 && requested != 0) {
        if (current & cMountBlocked)
            return false;
        if (!tryChangeRideState(mRideState, current, requested, cRiderTypeMask | cMountBlocked))
            return false;
        onRideStateChanged(previous);
        mAppliedRideState = requested;
        return true;
    }
    if (previous != 0 && requested == 0) {
        if (!tryChangeRideState(mRideState, current, requested, cRiderTypeMask))
            return false;
        onRideStateChanged(previous);
        return true;
    }
    return previous == 0 && requested == 0;
}

bool Rideable::ProcLink::isActiveHorse() const {
    auto* mgr = HorseMgr::instance();
    return mgr && mgr->isActiveHorse(mActor);
}

bool Rideable::ProcLink::isLinkedToHorseMgr() const {
    auto* mgr = HorseMgr::instance();
    return mgr && mgr->isLinkedToActor(mActor);
}

void Rideable::ProcLink::markAsHorseMgrHorseMaybe() {
    mAppliedRideState = 1;
}

bool Rideable::ProcLink::isAnimalMaybe() {
    return false;
}

bool Rideable::ProcLink::isAlertEnabledMaybe() {
    return false;
}

f32 Rideable::ProcLink::getAlertProbability() {
    return 0.0f;
}

f32 Rideable::ProcLink::getAlertFramesMin() {
    return 0.0f;
}

f32 Rideable::ProcLink::getAlertFramesMax() {
    return 0.0f;
}

f32 Rideable::ProcLink::getRiderBindOffsetY() {
    return 0.0f;
}

bool Rideable::ProcLink::handleMessageMaybe(const ksys::Message& message) {
    return message.getType().value == 0x0380001f;
}

}  // namespace uking::act
