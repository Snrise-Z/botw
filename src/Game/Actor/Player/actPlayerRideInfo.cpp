#include "Game/Actor/Player/actPlayer.h"

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::act {

Player::RideInfo::RideInfo(ksys::act::Actor* owner) : FootRotationRideInfo(owner) {}

Player::RideInfo::~RideInfo() {
    if (mFixedCs) {
        ksys::phys::Constraint::destroy(mFixedCs);
        mFixedCs = nullptr;
    }
}

void Player::RideInfo::destroyFixedCs() {
    if (mFixedCs) {
        ksys::phys::Constraint::destroy(mFixedCs);
        mFixedCs = nullptr;
    }
}

void Player::RideInfo::stopRotation() {
    FootRotationRideInfo::stopRotation();

    mRidingBody = mOwner->findPhysicsBodyByName("Player", "Riding");
    if (mRidingBody && mFixedCs)
        mRidingBody->setGravityFactor(0.0f);

    mFlags.makeAllZero();
}

// NON_MATCHING: codegen-only differences -- the empty temporary string is addressed directly
// instead of through the shared constant, the bitwise operations use different operands, and the
// stack frame and temporaries are laid out slightly differently. The logic is identical.
void Player::RideInfo::updateRideState() {
    if (mRiddenActorLink.isAccessingSpecifiedProcUnsafe(mOwner))
        return;

    ksys::act::Actor* mount =
        sead::DynamicCast<ksys::act::Actor>(mRiddenActorLink.getProc(nullptr, mOwner));
    if (!mount)
        return;

    Rideable* rideable = mount->getRideable();
    if (!rideable)
        return;

    uking::act::PlayerBase* player = sead::DynamicCast<uking::act::PlayerBase>(mOwner);

    if (rideable->getEffectiveGear() == 0 &&
        mOwner->getASList()->getCurrentASName(0, 0) == "HorseWait") {
        sead::SafeString empty("");
        if (mount->getASList()->invokeSequenceCallback(0x2e, &empty, 0, 0,
                                                       &ksys::as::startASCallback8, 0, true)) {
            mOwner->getASList()->goLimpFromHeadShotMaybe(0x2f, empty, 0);
        } else {
            mOwner->getASList()->goLimpFromHeadShotMaybe(0x2f, "Wait", 0);
        }
    }

    HorseBase* mane = rideable->getManeGrabbedActor();
    HorseBase* reins = rideable->getReinsActor();
    if (reins) {
        reins->mAttachedActorLink.acquire(mOwner, false);
        reins->mGrabbedFlags.changeBit(0, !mOwner->getASList()->invokeSequenceCallbackOnAnySequence(
                                              0x24, nullptr, &ksys::as::startASCallback8, 0, true));
        reins->mGrabbedFlags.changeBit(1, !mOwner->getASList()->invokeSequenceCallbackOnAnySequence(
                                              0x25, nullptr, &ksys::as::startASCallback8, 0, true));
        if (mane) {
            mane->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
            mane->mGrabbedFlags.setBit(3);
        }
    } else if (mane) {
        if (mOwner->getASList()->invokeSequenceCallbackOnAnySequence(
                0x25, nullptr, &ksys::as::startASCallback8, 0, true)) {
            mane->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
            mane->mGrabbedFlags.setBit(3);
        } else {
            mane->mAttachedActorLink.acquire(mOwner, false);
            mane->wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }

    HorseBase* saddle = rideable->getSaddleActor();
    if (saddle) {
        ksys::act::Actor* attached = (player && player->isDismountRequested()) ? nullptr : mOwner;
        saddle->mAttachedActorLink.acquire(attached, false);
        saddle->mGrabbedFlags.changeBit(0,
                                        !mOwner->getASList()->invokeSequenceCallbackOnAnySequence(
                                            0x26, nullptr, &ksys::as::startASCallback8, 0, true));
        saddle->mGrabbedFlags.changeBit(1,
                                        !mOwner->getASList()->invokeSequenceCallbackOnAnySequence(
                                            0x27, nullptr, &ksys::as::startASCallback8, 0, true));
    }

    if (ksys::gdt::Manager::instance() && !(rideable->getProcLink().mRideState & (1 << 10)) &&
        (player->mPlayerFlags & 1)) {
        ksys::gdt::Manager::instance()->setBoolNoCheck_(true, "Horse_IsRide");
    }
}

// NON_MATCHING: codegen-only differences -- the bitwise operations take their operands in the
// other order and the final call is not turned into a tail call. The logic is identical.
void Player::RideInfo::detachRidingConstraint() {
    if (!mFixedCs || !mRidingBody)
        return;

    // The original keeps the bit indices in memory; volatile stops the compiler from folding
    // them away.
    const volatile s32 attached_bit = 0;
    if (!mFlags.isOnBit(attached_bit))
        return;

    const volatile s32 detaching_bit = 2;
    mFlags.setBit(detaching_bit);
    mFixedCs->disable();
    mRidingBody->removeFromWorld();
}

}  // namespace uking::act
