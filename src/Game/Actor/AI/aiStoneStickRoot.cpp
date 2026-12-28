#include "Game/Actor/AI/aiStoneStickRoot.h"
#include "Game/GearMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/Constraint/physFixedCs.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

StoneStickRoot::StoneStickRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

StoneStickRoot::~StoneStickRoot() {
    if (mConstraint) {
        ksys::phys::Constraint::destroy(mConstraint);
        mConstraint = nullptr;
    }
}

bool StoneStickRoot::hasUpdateForPreDeleteCb() {
    return true;
}

bool StoneStickRoot::updateForPreDelete() {
    if (mConstraint && mConstraint->isEnabled())
        return false;
    return true;
}

bool StoneStickRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StoneStickRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void StoneStickRoot::leave_() {
    if (mConstraint)
        mConstraint->disable();
    if (mLeftStopper)
        mLeftStopper->removeFromWorld();
    if (mRightStopper)
        mRightStopper->removeFromWorld();

    if (GearMgr::instance()) {
        if (mActor && mActor->getPhysics())
            mActor->getPhysics()->assignSystemGroupHandler(nullptr);
        mGearGroupHandler = nullptr;
    }
}

// NON_MATCHING: the original also checks the message address. ActionBase dispatches a valid
// reference, so the compiler omits that test and loads the gear group handler earlier.
bool StoneStickRoot::handleMessage_(const ksys::Message& message) {
    if (!mGearGroupHandler)
        return false;

    auto* gears = GearMgr::instance();
    if (!gears)
        return false;

    // Stasis starts propagate to the child; only the end message is consumed here.
    if (message.getType().value == 0x03000003) {
        gears->setStopped(true);
    } else if (message.getType().value == 0x03000004) {
        gears->setStopped(false);
        return true;
    }
    return false;
}

void StoneStickRoot::loadParams_() {
    getStaticParam(&mFixPoint_s, "FixPoint");
}

}  // namespace uking::ai
