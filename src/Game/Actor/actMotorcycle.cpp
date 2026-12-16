#include "Game/Actor/actMotorcycle.h"

#include <new>

#include <math/seadMathCalcCommon.h>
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

ksys::phys::NavMeshCharacter* Motorcycle::getNavMeshCharacter() {
    return mNavMeshCharacter;
}

Rideable::ProcLink* Motorcycle::getRiderLink() {
    return mRiderLink;
}

f32 Motorcycle::getWarpEffectValue() {
    return mWarpEffectValue;
}

// NON_MATCHING: only instruction scheduling and register allocation differ; the compiler recombines
// the transform bases for the suspension position instead of reusing the values kept live for the
// wheel anchor, so the arithmetic and results are unchanged.
void Motorcycle::calcFrontWheelAnchorPos(sead::Vector3f* suspension_pos,
                                         sead::Vector3f* anchor_pos) {
    const sead::Matrix34f mtx = mChassisBody->getTransform();
    const sead::Vector3f base0 = mtx.getBase(0);
    const sead::Vector3f base1 = mtx.getBase(1);
    const sead::Vector3f base2 = mtx.getBase(2);

    const sead::Vector3f anchor = mtx.getTranslation() + base1 * 0.37f + base2 * 0.63f;
    sead::Vector3f dir = mFrontWheel->mBody->getPosition() - anchor;
    dir.normalize();
    *anchor_pos = anchor + dir * 0.4f;

    *suspension_pos = mChassisBody->getPosition() + base0 * 0.0f + base1 * 1.15f + base2 * 0.5f;
}

// NON_MATCHING: only instruction scheduling and register allocation differ; the compiler recombines
// the transform bases for the suspension position instead of reusing the values kept live for the
// wheel anchor, so the arithmetic and results are unchanged.
void Motorcycle::calcRearWheelAnchorPos(sead::Vector3f* suspension_pos,
                                        sead::Vector3f* anchor_pos) {
    const sead::Matrix34f mtx = mChassisBody->getTransform();
    const sead::Vector3f base0 = mtx.getBase(0);
    const sead::Vector3f base1 = mtx.getBase(1);
    const sead::Vector3f base2 = mtx.getBase(2);

    const sead::Vector3f anchor = mtx.getTranslation() + base1 * 0.475f - base2 * 0.27f;
    sead::Vector3f dir = mRearWheel->mBody->getPosition() - anchor;
    dir.normalize();
    *anchor_pos = anchor + dir * 0.5f;

    *suspension_pos = mChassisBody->getPosition() + base0 * 0.0f + base1 * 1.15f - base2 * 0.36f;
}

void Motorcycle::setWarpEffectValue(f32 value) {
    mContactLayerLock.lock();
    mWarpEffectPending = true;
    mWarpEffectValue = value;
    mContactLayerLock.unlock();
}

bool Motorcycle::isFellOverMaybe() const {
    return (mFlags.isOnBit(KnockedDown) || mFlags.isOnBit(FallenOver)) &&
           mFlags.isOnBit(HasChassisContact);
}

bool Motorcycle::isDonutSpinning() const {
    return mFlags.isOnBit(DonutSpinning);
}

f32 Motorcycle::getAirPitchStick() const {
    if (mMotionState == MotionState::Airborne || mMotionState == MotionState::AirborneSteer)
        return mSmoothedStickY;
    return 0.0f;
}

void Motorcycle::hideMaybe() {
    mFlags.setBit(Hidden);
    updateBodyContactLayers();
}

void Motorcycle::showMaybe() {
    mFlags.resetBit(Hidden);
    updateBodyContactLayers();
}

void Motorcycle::requestJump() {
    mFlags.setBit(RequestJump);
}

void Motorcycle::setSkipParkedStateMaybe() {
    mFlags.setBit(SkipParkedState);
}

void Motorcycle::setAccelMaybe(f32 accel) {
    const f32 previous = mAccelInput;
    if (accel > 0.0f && previous == 0.0f)
        mThrottleState = ThrottleState::Pressed;
    else if (accel == 0.0f && previous == 1.0f)
        mThrottleState = ThrottleState::Released;
    mAccelInput = accel;
}

f32 Motorcycle::getBrakeInput() const {
    constexpr u64 cDriftMask = (u64(1) << Drifting) | (u64(1) << DriftCharging);
    if (!mFlags.isOnAll(cDriftMask))
        return mBrakeInput;
    return 0.0f;
}

void Motorcycle::setRigidBodiesDynamic() {
    if (!mFlags.isOnBit(RigidBodiesFixed))
        return;
    mFlags.resetBit(RigidBodiesFixed);
    mChassisBody->changeMotionType(ksys::phys::MotionType::Dynamic);
    mFrontWheel->mBody->changeMotionType(ksys::phys::MotionType::Dynamic);
    mRearWheel->mBody->changeMotionType(ksys::phys::MotionType::Dynamic);
}

void Motorcycle::setRigidBodiesFixed() {
    if (mFlags.isOnBit(RigidBodiesFixed))
        return;
    mFlags.setBit(RigidBodiesFixed);
    mChassisBody->changeMotionType(ksys::phys::MotionType::Fixed);
    mFrontWheel->mBody->changeMotionType(ksys::phys::MotionType::Fixed);
    mRearWheel->mBody->changeMotionType(ksys::phys::MotionType::Fixed);
}

sead::Vector3f Motorcycle::getChassisUpDir() const {
    if (!mChassisBody)
        return sead::Vector3f(0.0f, 1.0f, 0.0f);
    return mChassisBody->getTransform().getBase(1);
}

void Motorcycle::getChassisCenterOfMass(sead::Vector3f* out) const {
    mChassisBody->getCenterOfMassInWorld(out);
}

sead::Vector3f Motorcycle::getChassisCenterOfMassVec() const {
    sead::Vector3f pos;
    mChassisBody->getCenterOfMassInWorld(&pos);
    return pos;
}

f32 Motorcycle::getDriftRateMaybe() const {
    if (!mFlags.isOnBit(Drifting))
        return 0.0f;
    return (mFrontDriftRate + mRearDriftRate) * 0.5f;
}

f32 Motorcycle::getFrontSteerAngleForAS() const {
    return sead::Mathf::clamp(mFrontSteerAngle / 42.5f, -1.0f, 1.0f) * 20.0f;
}

f32 Motorcycle::getTurnRateNormalized() const {
    return sead::Mathf::clamp(mTurnRate / -45.0f, -1.0f, 1.0f);
}

f32 Motorcycle::getWheelieAngleRateMaybe() const {
    if (mMotionState == MotionState::Wheelie || mMotionState == MotionState::WheeliePeak)
        return mWheelieAngleRate / -35.0f;
    return 0.0f;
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
