#include "Game/Actor/AI/aiRuinGuardianRoot.h"

#include "Game/Actor/actActorObserver.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

// Tag that collided actors must carry to receive the "basic sig" message while sweeping.
constexpr u32 cCollidedActorTag = 0xF42C303;
// "Basic sig" message type, used to tell nearby actors that the guardian is about to drop.
constexpr u32 cBasicSigMessageType = 0x08000004;

}  // namespace

RuinGuardianRoot::RuinGuardianRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RuinGuardianRoot::~RuinGuardianRoot() = default;

bool RuinGuardianRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RuinGuardianRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mCounter = 0;
}

// NON_MATCHING: pure codegen difference. The compiler acquires the collision info lock before
// setting up the colliding-body iterator (the original evaluates the iterator first) and assigns
// registers and stack slots differently; every call, branch and side effect is identical.
void RuinGuardianRoot::calc_() {
    auto* actor = getActor();

    if (mCounter < *mSweepFrame_s) {
        if (auto* body = actor->getMainBody()) {
            if (auto* collision_info = body->getCollisionInfo()) {
                collision_info->lock();
                for (auto& colliding : collision_info->getCollidingBodies()) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    uking::act::getCollidedActorMaybe(&accessor, colliding.bodies[1]);
                    if (accessor.hasTag(cCollidedActorTag))
                        actor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                                ksys::MessageType(cBasicSigMessageType), nullptr,
                                                true);
                }
                collision_info->unlock();
            }
        }
        ++mCounter;
    }

    if (actor->getMtx().m[1][1] < *mDropThreshold_s) {
        if (!actor->isWaitRevivalForDrop()) {
            actor->setRevivalFlagForDrop(true);
            actor->createDrops(false, false);
        }
        if (!actor->checkLinkBasicSig())
            actor->emitBasicSigOn();
    }
}

void RuinGuardianRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RuinGuardianRoot::loadParams_() {
    getStaticParam(&mSweepFrame_s, "SweepFrame");
    getStaticParam(&mDropThreshold_s, "DropThreshold");
}

}  // namespace uking::ai
