#include "Game/Actor/AI/aiAncientNecklaceBall.h"

#include "Game/Actor/AI/aiMessageReceiverDropNecklacePart.h"
#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// The "吊るす" (hang) child state the ball switches to while it hangs from the actor that holds
// the giant necklace.
constexpr const char* cHangChildName = "吊るす";
// Name of the rigid body group that holds the actor's chemical (element) body.
constexpr const char* cChemicalBodyGroupName = "Chemical";
// Message type sent by uking::ai::MessageSenderDropNecklacePart.
constexpr u32 cDropNecklacePartMessageType = 0x080000ab;

AncientNecklaceBall::AncientNecklaceBall(const InitArg& arg)
    : PlayASSwitch(arg), mDropSender(&getActor()->getMessageTransceiver(), getActor()) {}

AncientNecklaceBall::~AncientNecklaceBall() = default;

// The member objects' destructors are defined in the same translation unit as the ball (as they
// are in the original), so the compiler inlines them into the ball's destructor and still emits
// the out-of-line complete object destructors that the two member vtables refer to.
MessageReceiverDropNecklacePart::~MessageReceiverDropNecklacePart() = default;
MessageSenderDropNecklacePart::~MessageSenderDropNecklacePart() = default;

// NON_MATCHING: the actor pointer that is needed again after the main body call is reloaded
// right after that call in the original, while it is reloaded just before the acquire call here
// (pure instruction scheduling difference).
bool AncientNecklaceBall::init_(sead::Heap* heap) {
    if (!PlayASSwitch::init_(heap))
        return false;

    if (auto* body = mActor->getMainBody())
        mInitialMaxAngularVelocity = body->getMaxAngularVelocity();

    // Tells the actor that receives the drop message which actor has to drop the ball.
    mDropSender.mProcLink.mLock.lock();
    mDropSender.mProcLink.mLink.acquire(mActor, false);
    mDropSender.mProcLink.mLock.unlock();
    return true;
}

void AncientNecklaceBall::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mGiantNecklaceActiveSaveFlag_m.isEmpty())
        ksys::gdt::setBoolByKey(true, mGiantNecklaceActiveSaveFlag_m, false);

    mTimer.reset(1.0f, 0.0f);
    PlayASSwitch::enter_(params);
}

void AncientNecklaceBall::leave_() {
    if (isCurrentChild(cHangChildName)) {
        if (auto* weapon = sead::DynamicCast<uking::act::Weapon>(mActor)) {
            weapon->drop(&sead::Vector3f::zero, false, false, nullptr, false);
            weapon->applyDrop();
            resetPhysics(true);
        }
    }

    PlayASSwitch::leave_();

    if (!mGiantNecklaceActiveSaveFlag_m.isEmpty())
        ksys::gdt::setBoolByKey(false, mGiantNecklaceActiveSaveFlag_m, false);
}

void AncientNecklaceBall::loadParams_() {
    PlayASSwitch::loadParams_();
    getStaticParam(&mLandNoiseLevel_s, "LandNoiseLevel");
    getMapUnitParam(&mGrabNodeIndex_m, "GrabNodeIndex");
    getMapUnitParam(&mGiantNecklaceActiveSaveFlag_m, "GiantNecklaceActiveSaveFlag");
}

// NON_MATCHING: the temporary that holds the "NodeName" parameter name is constructed once in the
// block that is shared by both branches here, while the original duplicates its construction into
// each of the two branches before they join (pure instruction scheduling difference).
void AncientNecklaceBall::changeToInitialChild() {
    if (mActor->getRootAi()->getI() == 5 || !mActor->getCreateArgBaseProcLink().hasProc()) {
        SimpleLiftable::changeToInitialChild();
        return;
    }

    enableWaterPhysicsBodies();
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAttachedMaybe);

    ksys::act::ai::InlineParamPack params;
    params.addActor(mActor->getCreateArgBaseProcLink(), "ParentActor", -1);

    const char* node_name = "Root";
    if (auto* parent = sead::DynamicCast<ksys::act::Actor>(
            mActor->getCreateArgBaseProcLink().getProc(nullptr, nullptr))) {
        if (*mGrabNodeIndex_m >= 0)
            node_name = parent->getGrabSlotNode(*mGrabNodeIndex_m).cstr();
    }

    params.addPointer(const_cast<char*>(node_name), "NodeName", ksys::AIDefParamType::String, -1);
    params.addBool(false, "IsKeepParentActor", -1);
    params.addVec3(sead::Vector3f::zero, "RotOffset", -1);
    params.addVec3(sead::Vector3f::zero, "TransOffset", -1);
    changeChild(cHangChildName, &params);
}

void AncientNecklaceBall::enableWaterPhysicsBodies() {
    auto* physics = mActor->getPhysics();
    if (!physics)
        return;

    if (auto* body = mActor->getMainBody()) {
        body->setContactLayerAndGroundHit(ksys::phys::ContactLayer::EntityHitOnlyWater,
                                          ksys::phys::GroundHit::HitAll);
        if (!body->isAddedToWorld()) {
            body->addToWorld();
            physics->restoreRigidBodySetSystemGroupHandlers();
        }
        body->setMaxAngularVelocity(6283.1855f);
        body->setNoCollisionResponse();
        body->changeMotionType(ksys::phys::MotionType::Keyframed);
    }

    if (auto* handler = uking::act::getSystemGroupHandlerFromProcLink(
            &mActor->getCreateArgBaseProcLink(), ksys::phys::ContactLayerType::Entity)) {
        physics->assignSystemGroupHandler(handler);
    }

    if (auto* group = physics->findBodyGroupByName(cChemicalBodyGroupName)) {
        if (group->getRigidBodies().size() != 0) {
            if (auto* body = group->getRigidBody(0)) {
                if (!body->isAddedToWorld())
                    body->addToWorld();
            }
        }
    }
}

void AncientNecklaceBall::resetPhysics(bool assign_system_group_handlers) {
    auto* physics = mActor->getPhysics();
    if (!physics)
        return;

    if (auto* body = mActor->getMainBody()) {
        physics->resetRigidBodyParam(body);
        if (!body->isAddedToWorld()) {
            body->addToWorld();
            physics->setSystemGroupHandlerForRigidBodySets();
        }
        body->setMaxAngularVelocity(mInitialMaxAngularVelocity);
        body->resetNoCollisionResponse();
        body->changeMotionType(ksys::phys::MotionType::Dynamic);

        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        body->setPosition(pos, ksys::phys::PropagateToLinkedMotions{true});

        auto velocity = body->getLinearVelocity();
        if (velocity.length() > 10.0f) {
            const f32 length = velocity.length();
            if (length > 0.0f)
                velocity.multScalar(10.0f / length);
            body->setLinearVelocity(velocity);
        }
        mActor->onInvalidState();
    }

    if (assign_system_group_handlers) {
        physics->assignSystemGroupHandler(physics->getSystemGroupHandler(0));
        physics->assignSystemGroupHandler(physics->getSystemGroupHandler(1));
    }

    if (auto* group = physics->findBodyGroupByName(cChemicalBodyGroupName)) {
        if (group->getRigidBodies().size() != 0) {
            if (auto* body = group->getRigidBody(0)) {
                if (!body->isAddedToWorld())
                    body->addToWorld();
            }
        }
    }
}

void AncientNecklaceBall::calc_() {
    if (isCurrentChild(cHangChildName)) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed() || mDropReceiver.mReceived) {
            if (mDropReceiver.mTargetLink.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&mDropReceiver.mTargetLink, &accessor);
                sead::Vector3f pos;
                ksys::act::acc::getMtxPos(accessor, &pos);
                sead::Vector3f actor_pos;
                mActor->getMtx().getTranslation(actor_pos);
                sead::Vector3f hit_pos;
                if (uking::act::raycastEntityGroundWithYOffsetActorGroup(
                        actor_pos, pos, 1, mActor, &hit_pos, nullptr, nullptr, 0.0f)) {
                    mTimer.reset(3.0f);
                    resetPhysics(false);

                    if (auto* physics = mActor->getPhysics()) {
                        auto mtx = mActor->getMtx();
                        mtx.setTranslation(pos);
                        physics->setMtxAndScale(mtx, false, false, mActor->getScale().x);
                    }
                } else {
                    resetPhysics(true);
                }
            } else {
                resetPhysics(true);
            }

            mDropReceiver.mReceived = false;
            mDropReceiver.mLink.reset();
            // Call resetPayload() through the base interface: the original dispatches it virtually.
            uking::act::MessageReceiverLink& receiver = mDropReceiver;
            receiver.resetPayload();
            changeToNormalChild();
            return;
        }
    }

    PlayASSwitch::calc_();
    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon()) {
        mTimer.reset(1.0f, 0.0f);
        if (auto* physics = mActor->getPhysics()) {
            physics->assignSystemGroupHandler(physics->getSystemGroupHandler(0));
            physics->assignSystemGroupHandler(physics->getSystemGroupHandler(1));
        }
    }
}

bool AncientNecklaceBall::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cDropNecklacePartMessageType) {
        auto* payload = static_cast<uking::act::LockedProcLink*>(message.getUserData());
        if (payload) {
            payload->mLock.lock();
            mDropReceiver.mTargetLink = payload->mLink;
            payload->mLock.unlock();

            mDropReceiver.mReceived = true;
            mDropReceiver.mSource = message.getSource();
            return true;
        }
    }

    return PlayASSwitch::handleMessage_(message);
}

void AncientNecklaceBall::onGrabbed() {
    if (auto* weapon = sead::DynamicCast<uking::act::Weapon>(mActor)) {
        weapon->drop(&sead::Vector3f::zero, false, false, nullptr, false);
        weapon->applyDrop();
    }

    if (auto* bind = mActor->getModelBindInfo()) {
        auto* actor = bind->getBoundActorMaybe(mActor);
        mDropSender.sendMessageToActorOnProcessingThread(*actor, true);
    }

    resetPhysics(true);
}

bool AncientNecklaceBall::isNormalState() const {
    if (SimpleLiftable::isNormalState())
        return true;

    return isCurrentChild(cHangChildName);
}

}  // namespace uking::ai
