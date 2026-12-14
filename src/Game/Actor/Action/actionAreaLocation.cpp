#include "Game/Actor/Action/actionAreaLocation.h"

#include "Game/Actor/Area/AreaLocationMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

AreaLocationInfo::AreaLocationInfo(ksys::act::Actor* actor)
    : MessageSender(&actor->getMessageTransceiver(), cMessageType) {}

AreaLocationInfo::~AreaLocationInfo() = default;

AreaLocation::AreaLocation(const InitArg& arg) : Action(arg), mInfo(getActor()) {}

AreaLocation::~AreaLocation() = default;

bool AreaLocation::init_(sead::Heap* heap) {
    uking::AreaLocationInfo info;
    info.mLink.acquire(getActor(), false);
    info.mName = mMessageID_m;
    info.mPriority = *mLocationPriority_m;

    s32 marker_id;
    const bool found = uking::ui::findMapMarkerIdByName(mMessageID_m, &marker_id);
    info.mType = found ? marker_id : -1;

    mInfo.mPayload.lock.lock();
    mInfo.mPayload.entering = true;
    copyAreaLocationMessageInfoMaybe(mInfo.mPayload.info, info);
    mInfo.mPayload.lock.unlock();

    return true;
}

// NON_MATCHING: instruction scheduling - the sender address is computed before the spin lock is
// acquired instead of after the payload is updated; the logic is identical.
void AreaLocation::enter_(ksys::act::ai::InlineParamPack* params) {
    if (getActor()->checkBasicSig() == mIsInArea)
        return;

    const bool entering = !mIsInArea;
    mIsInArea = entering;

    mInfo.mPayload.lock.lock();
    mInfo.mPayload.entering = entering;
    mInfo.mPayload.lock.unlock();

    mInfo.sendMessage(*AreaLocationMgr::instance()->getMessageTransceiverId(), true);
}

// NON_MATCHING: register allocation - the sender address is recomputed after the actor-deleted
// check instead of being kept live across it; the logic is identical.
void AreaLocation::leave_() {
    if (!mIsInArea)
        return;

    mIsInArea = false;
    mInfo.mPayload.lock.lock();
    mInfo.mPayload.entering = false;
    mInfo.mPayload.lock.unlock();

    if (isActorDeletedOrDeleting())
        return;

    mInfo.sendMessage(*AreaLocationMgr::instance()->getMessageTransceiverId(), true);
}

void AreaLocation::loadParams_() {
    getMapUnitParam(&mLocationPriority_m, "LocationPriority");
    getMapUnitParam(&mMessageID_m, "MessageID");
}

// NON_MATCHING: instruction scheduling - the sender address is computed before the spin lock is
// acquired instead of after the payload is updated; the logic is identical.
void AreaLocation::calc_() {
    if (getActor()->checkBasicSig() == mIsInArea)
        return;

    const bool entering = !mIsInArea;
    mIsInArea = entering;

    mInfo.mPayload.lock.lock();
    mInfo.mPayload.entering = entering;
    mInfo.mPayload.lock.unlock();

    mInfo.sendMessage(*AreaLocationMgr::instance()->getMessageTransceiverId(), true);
}

}  // namespace uking::action
