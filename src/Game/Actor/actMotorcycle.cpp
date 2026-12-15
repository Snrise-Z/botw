#include "Game/Actor/actMotorcycle.h"

#include <new>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

Motorcycle* Motorcycle::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Motorcycle(arg);
}

// NON_MATCHING: the two non-virtual thunks the compiler emits for this destructor differ only in
// register allocation (they keep the adjusted pointer in a callee-saved register instead of
// recomputing the object pointer); the destructor itself matches.
Motorcycle::~Motorcycle() {
    if (auto* link = mRiderLink) {
        delete link;
        mRiderLink = nullptr;
    }
    if (auto* character = mNavMeshCharacter) {
        delete character;
        mNavMeshCharacter = nullptr;
    }
    destroyMotorcycleBoneKeys(&mBoneKeys);
}

void Motorcycle::onPreDeleteStart_(PrepareArg& arg) {
    DynamicActor::onPreDeleteStart_(arg);
}

void Motorcycle::preDelete2_(const PreDeleteArg& arg) {
    DynamicActor::preDelete2_(arg);

    delete mRiderLink;
    mRiderLink = nullptr;
    delete mNavMeshCharacter;
    mNavMeshCharacter = nullptr;
    if (mUserTag) {
        mChassisBody->setUserTag(nullptr);
        mFrontWheel->mBody->setUserTag(nullptr);
        mRearWheel->mBody->setUserTag(nullptr);
        delete mUserTag;
        mUserTag = nullptr;
    }
    if (mFrontWheelConstraint) {
        ksys::phys::Constraint::destroy(mFrontWheelConstraint);
        mFrontWheelConstraint = nullptr;
    }
    if (mRearWheelConstraint) {
        ksys::phys::Constraint::destroy(mRearWheelConstraint);
        mRearWheelConstraint = nullptr;
    }
    if (auto* wheel = mFrontWheel) {
        if (wheel->mConstraintA)
            ksys::phys::Constraint::destroy(wheel->mConstraintA);
        if (wheel->mConstraintB)
            ksys::phys::Constraint::destroy(wheel->mConstraintB);
        if (wheel->mContactListener)
            wheel->mContactListener->~MotorcycleWheelContactListener();
        delete wheel;
        mFrontWheel = nullptr;
    }
    if (auto* wheel = mRearWheel) {
        if (wheel->mConstraintA)
            ksys::phys::Constraint::destroy(wheel->mConstraintA);
        if (wheel->mConstraintB)
            ksys::phys::Constraint::destroy(wheel->mConstraintB);
        if (wheel->mContactListener)
            wheel->mContactListener->~MotorcycleWheelContactListener();
        delete wheel;
        mRearWheel = nullptr;
    }
}

bool Motorcycle::shouldUnload(u32* out_reason) {
    u32 reason = 0;
    return Actor::shouldUnloadBecauseOfDistance(&reason);
}

bool Motorcycle::handleActorMessage(const ksys::Message* message) {
    if (DynamicActor::handleActorMessage(message))
        return true;
    return mRiderLink->handleMessageMaybe(*message);
}

ksys::act::BaseProc::InitResult Motorcycle::init_() {
    searchModelHandles();
    return InitResult::Ok;
}

// NON_MATCHING: the compiler lowers the final chassis check by returning early when the chassis
// is null, while the original reuses a single "chassis is null" value in both flag checks; the
// conditions and the calls themselves are unchanged. Codegen only.
void Motorcycle::updateBodyContactLayers() {
    auto* chassis = mChassisBody;
    const bool front_wheel = mFrontWheel && mFrontWheel->mBody;
    const bool rear_wheel = mRearWheel && mRearWheel->mBody;

    if (chassis)
        chassis->setContactNone();
    if (front_wheel) {
        mFrontWheel->mBody->setContactNone();
        mFrontWheel->mBody->enableContactLayer(ksys::phys::ContactLayer::EntityRope);
        mFrontWheel->mBody->enableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
    }
    if (rear_wheel) {
        mRearWheel->mBody->setContactNone();
        mRearWheel->mBody->enableContactLayer(ksys::phys::ContactLayer::EntityRope);
        mRearWheel->mBody->enableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
    }

    if (mFlags.isOnBit(Hidden)) {
        if (chassis)
            mChassisBody->setContactAll();
        if (front_wheel)
            mFrontWheel->mBody->setContactAll();
        if (rear_wheel)
            mRearWheel->mBody->setContactAll();
    } else if (mFlags.isOnBit(ContactLayerOverride)) {
        if (chassis)
            mChassisBody->setContactAll();
        if (front_wheel)
            mFrontWheel->mBody->setContactAll();
        if (rear_wheel)
            mRearWheel->mBody->setContactAll();
    } else if (mFlags.isOnBit(Crash)) {
        if (chassis) {
            mChassisBody->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
            mChassisBody->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
        }
        if (front_wheel) {
            mFrontWheel->mBody->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
            mFrontWheel->mBody->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
        }
        if (rear_wheel) {
            mRearWheel->mBody->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
            mRearWheel->mBody->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
        }
    } else {
        const bool chassis_null = !chassis;
        const bool enable_player = mFlags.isOnBit(FrontWheelContact) && !chassis_null;
        const bool enable_ragdoll = mFlags.isOnBit(RearWheelContact) && !chassis_null;
        if (enable_player)
            mChassisBody->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
        if (enable_ragdoll)
            mChassisBody->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    }
}

// NON_MATCHING: the compiler keeps the RTTI guard variable address in a callee-saved register and
// reuses it for the repeated checks instead of recomputing it; the checks and calls themselves are
// unchanged. Codegen only.
bool Motorcycle::ContactCallback::invoke(
    ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
    const ksys::phys::ContactPointInfo::Event& event) {
    // If the motorcycle touches an actor that has the "rolling body" tag, ignore the contact.
    if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(event.body->getUserTag())) {
        ksys::act::ActorLinkConstDataAccess accessor;
        tag->acquireActor(&accessor);
        if (accessor.hasTag(0x8548144d)) {
            *should_disable = ksys::phys::ContactPointInfo::ShouldDisableContact::Yes;
            return false;
        }
    }

    // The player's rolling body can also be ignored.
    if (event.body->getContactLayer() == ksys::phys::ContactLayer::EntityRagdoll) {
        if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(event.body->getUserTag())) {
            ksys::act::ActorLinkConstDataAccess accessor;
            tag->acquireActor(&accessor);
            if (!accessor.isPlayerProfile()) {
                *should_disable = ksys::phys::ContactPointInfo::ShouldDisableContact::Yes;
                return false;
            }

            if (accessor.isPlayerProfile() && event.body->getHkBodyName() == "RollingBody") {
                *should_disable = ksys::phys::ContactPointInfo::ShouldDisableContact::Yes;
                return false;
            }
        }
    }

    return true;
}

}  // namespace uking::act
