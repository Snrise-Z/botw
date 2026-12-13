#include "Game/Actor/Action/actionEventDisableContactIdle.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

EventDisableContactIdle::EventDisableContactIdle(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventDisableContactIdle::~EventDisableContactIdle() {
    if (mContactPointInfo) {
        ksys::phys::ContactPointInfo::free(mContactPointInfo);
        mContactPointInfo = nullptr;
    }
}

bool EventDisableContactIdle::init_(sead::Heap* heap) {
    mContactPointInfo =
        ksys::phys::ContactPointInfo::make(heap, 1, sead::SafeString::cEmptyString, 1, 0, 0);
    if (!mContactPointInfo)
        return false;

    mContactPointInfo->setContactCallback(&mCallback);
    mContactPointInfo->subscribeAllLayers();
    return true;
}

void EventDisableContactIdle::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    mPrevContactPointInfo = body->getContactPointInfo();
    body->setContactPointInfo(mContactPointInfo);
}

void EventDisableContactIdle::leave_() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    body->setContactPointInfo(mPrevContactPointInfo);
    mPrevContactPointInfo = nullptr;
}

void EventDisableContactIdle::loadParams_() {
    getDynamicParam(&mContactType_d, "ContactType");
}

void EventDisableContactIdle::calc_() {
    mFlags.set(Flag::Changeable);
    setFinished();
}

// NON_MATCHING: identical logic; clang keeps the contact layer in a stack slot between the layer
// getter and the mask test instead of in a register.
bool EventDisableContactIdle::ContactCallback::invoke(
    ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
    const ksys::phys::ContactPointInfo::Event& event) {
    if (!event.body)
        return true;

    if (mContactLayerMask.isOnBit(int(event.body->getContactLayer()))) {
        *should_disable = ksys::phys::ContactPointInfo::ShouldDisableContact::Yes;
        return false;
    }
    return true;
}
}  // namespace uking::action
