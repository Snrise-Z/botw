#include "Game/Actor/Camera/Action/actionCameraEventAnimBase.h"

#include <prim/seadDelegate.h>
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Event/EventMgr.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

CameraEventAnimBase::CameraEventAnimBase(const InitArg& arg)
    : CameraEvent(arg), mTargetActorMtx(sead::Matrix34f::ident) {}

bool CameraEventAnimBase::shouldSetCameraFlag4000() const {
    return false;
}

void CameraEventAnimBase::resetElapsedTime() {}

void CameraEventAnimBase::updateElapsedTime() {}

bool CameraEventAnimBase::isAbsolute() const {
    return false;
}

// NON_MATCHING: this build forms the destination link address once in the common event actor
// and speaker assignment path instead of computing it in both branches.
void CameraEventAnimBase::resolveTargetActorLink() {
    // Retry a lost link only if we never obtained the actor's transform.
    if (mTargetState == TargetState::Actor && !(mFlags & cHasTargetMtx) && !mBaseProcLink.hasProc())
        mTargetState = TargetState::Pending;
    if (mTargetState != TargetState::Pending)
        return;

    switch (static_cast<TargetType>(s8(getTargetActor()))) {
    case TargetType::None:
        mTargetState = TargetState::None;
        break;
    case TargetType::EventActor:
        mBaseProcLink = *ksys::act::getBaseProcLinkForActorOrDummy(getActor());
        if (mBaseProcLink.hasProc())
            mTargetState = TargetState::Actor;
        break;
    case TargetType::Player: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::acquirePlayerActor_0(&accessor);
        accessor.linkAcquire(&mBaseProcLink);
        if (mBaseProcLink.hasProc())
            mTargetState = TargetState::Actor;
        break;
    }
    case TargetType::Speaker:
        mBaseProcLink = event::EventMgr::instance()->getSpeakerLink();
        if (mBaseProcLink.hasProc())
            mTargetState = TargetState::Actor;
        break;
    case TargetType::NamedActor: {
        sead::Delegate1<CameraEventAnimBase, ksys::act::ActorLinkConstDataAccess*> actor_delegate(
            this, &CameraEventAnimBase::onTargetActorFound);
        sead::Delegate1<CameraEventAnimBase, ksys::map::Object*> pre_actor_delegate(
            this, &CameraEventAnimBase::onTargetPreActorFound);
        act::findActorOrPreActorByNameNearCamera(getActor(), getActorName(), getUniqueName(),
                                                 &actor_delegate, &pre_actor_delegate);
        break;
    }
    }
}

// NON_MATCHING: the compiler tests the no-target byte before the player case, without a separate
// sign extension. The outgoing message type occupies a different stack slot.
void CameraEventAnimBase::updateTargetActor() {
    const auto target = static_cast<TargetType>(s8(getTargetActor()));
    if (target == TargetType::Player) {
        resolveTargetActorLink();
        updateTargetActorMtx();
    } else if (target == TargetType::None) {
        mTargetState = TargetState::None;
    } else if (auto* actor = getActor()) {
        if (getTargetActor() != u8(TargetType::None)) {
            ksys::act::ActorLinkConstDataAccess accessor(actor);
            sendMessageMaybe(*accessor.getMessageTransceiverId(), 0x8800007, nullptr);
        }
    }
}

void CameraEventAnimBase::checkTargetWaitTimeout() {
    if (mTargetState != TargetState::Pending)
        return;
    const s32 timeout = act::getEventCameraWaitTimeoutFramesMaybe();
    if (mTargetWaitFrames >= timeout)
        return;
    ++mTargetWaitFrames;
    if (timeout > mTargetWaitFrames)
        return;

    // Gather the event and actor names for the timeout diagnostic.
    auto* actor = getActor();
    sead::FixedSafeString<128> event_name;
    sead::FixedSafeString<128> flow_path;
    ksys::evt::getActiveEventFlowPath(actor, &event_name, &flow_path);
    sead::FixedSafeString<128> active_path;
    ksys::evt::getActiveEventFlowPath(actor, &active_path);
    sead::FixedSafeString<128> suffix;
    const auto& unique_name = getUniqueName();
    if (!unique_name.isEmpty())
        suffix.format("(%s)", unique_name.cstr());
    setFailed();
}

}  // namespace uking::action
