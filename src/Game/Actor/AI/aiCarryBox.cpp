#include "Game/Actor/AI/aiCarryBox.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

/// Subscribes the carry box to the layers of the ground and of the objects it can rest on.
KSYS_ALWAYS_INLINE void subscribeGroundLayers(ksys::phys::ContactPointInfo* info) {
    info->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
    info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundRough);
    info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);
    info->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
    info->subscribeLayer(ksys::phys::ContactLayer::EntityTree);
    info->subscribeLayer(ksys::phys::ContactLayer::EntityAirWall);
}

/// Clears the actor link and the payload of a grab message receiver.
KSYS_ALWAYS_INLINE void resetGrabReceiver(uking::act::MessageReceiverLink& receiver) {
    receiver.mReceived = false;
    receiver.mLink.reset();
    receiver.resetPayload();
}

}  // namespace

CarryBox::CarryBox(const InitArg& arg) : Ai(arg), mSlots(mActor) {}

CarryBox::~CarryBox() = default;

KSYS_ALWAYS_INLINE void CarryBox::changeToHeldChild(ksys::act::Actor* actor) {
    if (auto* physics = actor->getPhysics())
        physics->resetRigidBodyMotion();
    ksys::act::disableAllAttClients(actor);
    resetGrabReceiver(mGrab);
    changeChild("所持");
}

bool CarryBox::init_(sead::Heap* heap) {
    mSlots.init(heap, false);
    if (auto* mgr = PlayerCarryBoxMgr::instance())
        mgr->setCarriedItemSlots(mActor, &mSlots);
    return true;
}

void CarryBox::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (sead::IsDerivedFrom<ksys::act::BaseProc>(actor->getConnectedCalcParent()) &&
        actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent)) {
        changeToHeldChild(mActor);
    } else {
        changeChild("通常");
    }

    mNumFramesInState = 0;

    auto* body = actor->getMainBody();
    if (!body)
        return;

    auto* info = body->getContactPointInfo();
    if (!info)
        return;

    info->setContactCallback(&mContactCallback);
    info->clearLayers();
    subscribeGroundLayers(info);
}

// NON_MATCHING: pure codegen difference. The end iterator is built into a temporary and passed
// to the comparison in our build, while the original inlines its construction and only compares
// the begin iterator's index against its point count. The logic is identical.
void CarryBox::calc_() {
    auto* actor = mActor;

    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mgr) {
        callDeleteAndCreateDropAndEmit(actor, 0);
        return;
    }

    ksys::phys::ContactPointInfo* info = nullptr;
    if (auto* physics = actor->getPhysics())
        info = physics->getContactPointInfo(0);
    if (!info) {
        callDeleteAndCreateDropAndEmit(actor, 0);
        return;
    }

    const bool has_contact = info->getNumContactPoints() != 0 && info->begin() != info->end();

    auto* body = actor->getMainBody();
    if (!body) {
        callDeleteAndCreateDropAndEmit(actor, 0);
        return;
    }

    if (mSlots.isHeldByPlayer() || mSlots.isInActiveCarryBoxDemo()) {
        if (actor->getConnectedCalcParent())
            actor->resetConnectedCalcParent(false);
        return;
    }

    if (mItemsLaunched)
        placeCarryBoxAtContactPoint(body, info, has_contact);
    else
        changeToCarriedOrNormalChild(body, info, has_contact);
}

void CarryBox::placeCarryBoxAtContactPoint(ksys::phys::RigidBody* body,
                                           ksys::phys::ContactPointInfo* info, bool has_contact) {
    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mgr) {
        callDeleteAndCreateDropAndEmit(mActor, 0);
        return;
    }

    if (!has_contact)
        return;

    if (body) {
        const auto it = info->begin();
        body->setPosition(
            it.getPointPosition(ksys::phys::ContactPointInfo::Iterator::Point::BodyB) -
            (*it)->separating_normal * 0.5f);
    }

    mgr->handleCarryBoxEventMaybe(2, &mSlots);
}

void CarryBox::changeToCarriedOrNormalChild(ksys::phys::RigidBody* body,
                                            ksys::phys::ContactPointInfo* info, bool has_contact) {
    auto* actor = mActor;

    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mgr) {
        callDeleteAndCreateDropAndEmit(actor, 0);
        return;
    }

    if (!mItemsLaunched) {
        if (isCarriedStateDroppedMaybe(actor)) {
            changeChild("通常");
            spillItemsAndSubscribeGroundContacts(body, has_contact);
            mItemsLaunched = true;
            return;
        }

        if (isCarriedStatePutMaybe(actor) &&
            !sead::IsDerivedFrom<ksys::act::BaseProc>(actor->getConnectedCalcParent())) {
            changeChild("通常");
            spillItemsAndSubscribeGroundContacts(body, has_contact);
            mItemsLaunched = true;
            return;
        }
    }

    if (mItemsLaunched || isCarriedStatePutMaybe(actor)) {
        if (has_contact) {
            changeChild("通常");
            spillItemsAndSubscribeGroundContacts(body, has_contact);
            mgr->handleCarryBoxEventMaybe(2, &mSlots);
            mItemsLaunched = true;
            return;
        }
    }

    // The box has to go back to the normal child once the current child is done and the manager
    // is not returning the items to the pouch.
    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && !isCurrentChild("通常") &&
        mgr->mFlags.isOff(PlayerCarryBoxMgr::Flag::IsReturningItems)) {
        if (!mItemsLaunched && mNumFramesInState >= 9) {
            changeChild("通常");
            spillItemsAndSubscribeGroundContacts(body, has_contact);
            mItemsLaunched = true;
            return;
        }

        changeChild("通常");
        mgr->handleCarryBoxEventMaybe(8, &mSlots);
        return;
    }

    ++mNumFramesInState;

    if (isCarriedStatePutMaybe(actor)) {
        if (!mIsReleaseNotified) {
            mgr->handleCarryBoxEventMaybe(1, &mSlots);
            mIsReleaseNotified = true;

            if (mgr->mFlags.isOn(PlayerCarryBoxMgr::Flag::IsPutMarkerInRange) && body) {
                if (auto* body_info = body->getContactPointInfo())
                    subscribeGroundLayers(body_info);
            }
        }
    } else if (mNumFramesInState <= 5) {
        if (has_contact) {
            mgr->handleCarryBoxEventMaybe(3, &mSlots);
            return;
        }
    } else if (body && mNumFramesInState == 10) {
        if (auto* body_info = body->getContactPointInfo())
            body_info->clearLayers();
    }

    if (isCurrentChild("通常")) {
        if (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent) ||
            mGrab.mReceived || actor->getAiInhibitor() ||
            (actor->getMapObject() &&
             actor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))) {
            changeToHeldChild(mActor);
            return;
        }

        if (!mIsNormalStateNotified) {
            mgr->onCarryBoxNormalMaybe(actor);
            mIsNormalStateNotified = true;
        }
    }

    if (!isCurrentChild("所持"))
        return;

    if (!getCurrentChild()->isFailed())
        return;

    if (mgr->mFlags.isOff(PlayerCarryBoxMgr::Flag::IsReturningItems))
        return;

    callDeleteAndCreateDropAndEmit(actor, 0);
}

void CarryBox::spillItemsAndSubscribeGroundContacts(ksys::phys::RigidBody* body, bool has_contact) {
    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mIsReleaseNotified && mgr) {
        mgr->handleCarryBoxEventMaybe(1, &mSlots);
        mIsReleaseNotified = true;
    }

    if (!mItemsLaunched) {
        mSlots.launchItemBodiesTowardTarget(body, has_contact);
        mItemsLaunched = true;
    }

    if (!body)
        return;

    if (auto* info = body->getContactPointInfo())
        subscribeGroundLayers(info);
}

void CarryBox::leave_() {
    if (auto* mgr = PlayerCarryBoxMgr::instance())
        mgr->handleCarryBoxEventMaybe(5, &mSlots);
}

bool CarryBox::updateForPreDelete() {
    return mSlots.areAllSlotsFree();
}

// NON_MATCHING: the block that returns false is emitted before the rest of the body instead of
// after it, so the branch that tests the receiver's received flag is inverted. The instructions
// and their order are otherwise the same.
bool CarryBox::handleMessage_(const ksys::Message& message) {
    auto* actor = mActor;
    if (isCurrentChild("通常") &&
        !actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent) &&
        !mGrab.mReceived) {
        if (mGrab.receive(message) & 1) {
            attachToLinkedActorAndResetCarriedState(mGrab, actor);
            return true;
        }
    }
    return false;
}

void CarryBox::loadParams_() {}

bool CarryBox::ContactCallback::invoke(
    ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
    const ksys::phys::ContactPointInfo::Event& event) {
    if (!event.body)
        return true;

    if (!event.body->getHkBodyName().startsWith("Motorcycle"))
        return true;

    if (should_disable)
        *should_disable = ksys::phys::ContactPointInfo::ShouldDisableContact::Yes;
    return false;
}

}  // namespace uking::ai
