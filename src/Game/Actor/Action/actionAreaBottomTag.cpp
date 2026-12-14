#include "Game/Actor/Action/actionAreaBottomTag.h"

#include "Game/Actor/actActorObserver.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

// Message 0x03000007: sent to an actor that the bottom tag observes.
static constexpr u32 cObservedActorMessage = 0x03000007;

AreaBottomTag::AreaBottomTag(const InitArg& arg) : AreaActionBase(arg) {}

AreaBottomTag::~AreaBottomTag() {
    mContactLayers.freeBuffer();
}

bool AreaBottomTag::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(7, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorSmallObject;
    mContactLayers[2].layer = ksys::phys::ContactLayer::SensorPlayer;
    mContactLayers[3].layer = ksys::phys::ContactLayer::SensorEnemy;
    mContactLayers[5].layer = ksys::phys::ContactLayer::SensorHorse;
    mContactLayers[4].layer = ksys::phys::ContactLayer::SensorNPC;
    mContactLayers[6].layer = ksys::phys::ContactLayer::SensorQueryOnly;
    return true;
}

void AreaBottomTag::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void AreaBottomTag::leave_() {
    AreaActionBase::leave_();
}

void AreaBottomTag::loadParams_() {}

void AreaBottomTag::calc_() {
    AreaActionBase::calc_();
}

// NON_MATCHING: the message type temporary is spilled to a slightly different stack slot, so its
// address is computed from the stack pointer instead of the frame pointer; the logic is identical.
bool AreaBottomTag::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor->hasProc())
        return false;

    getActor()->sendMessageMaybe(*accessor->getMessageTransceiverId(),
                                 ksys::MessageType(cObservedActorMessage), nullptr, true);
    return false;
}

// NON_MATCHING: the base observer's result is negated rather than tested directly, and the contact
// layer temporary stays in a register instead of being spilled to the stack; the logic is
// identical.
bool AreaBottomTag::shouldIgnoreBody(const void* body) {
    bool ignore = true;

    if (!ActorObserver::shouldIgnoreBody(body) && body) {
        const auto* rigid_body = static_cast<const ksys::phys::RigidBody*>(body);
        const ksys::phys::ContactLayer layer = rigid_body->getContactLayer();
        if (layer != ksys::phys::ContactLayer::SensorQueryOnly) {
            ignore = false;
        } else {
            ksys::act::ActorLinkConstDataAccess accessor;
            uking::act::getCollidedActorMaybe(&accessor,
                                              const_cast<ksys::phys::RigidBody*>(rigid_body));
            if (accessor.hasProc())
                ignore = !accessor.isWeaponProfile();
        }
    }

    return ignore;
}

const sead::Buffer<uking::act::ObserverContactLayer>* AreaBottomTag::getContactLayers() const {
    return &mContactLayers;
}

}  // namespace uking::action
