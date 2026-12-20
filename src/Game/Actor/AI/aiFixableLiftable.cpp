#include "Game/Actor/AI/aiFixableLiftable.h"

#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {
/// Sent when the actor is hit while it is frozen by the Stasis rune.
constexpr u32 cStasisHitMessageType = 0x03000004;
/// Asks the actor to apply a move trigger force.
constexpr u32 cMoveTriggerMessageType = 0x03000014;
}  // namespace

FixableLiftable::FixableLiftable(const InitArg& arg) : SimpleLiftable(arg) {}

// NON_MATCHING: the original inlines MessageReceiverLifted's destructor here (through
// SimpleLiftable's inline destructor); that destructor is defined out of line, so this one
// calls it instead. Codegen only.
FixableLiftable::~FixableLiftable() = default;

bool FixableLiftable::init_(sead::Heap* heap) {
    return SimpleLiftable::init_(heap);
}

void FixableLiftable::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleLiftable::enter_(params);
}

void FixableLiftable::leave_() {
    SimpleLiftable::leave_();
}

void FixableLiftable::loadParams_() {
    getStaticParam(&mCancelFixedScale_s, "CancelFixedScale");
    getMapUnitParam(&mIsFixedPlace_m, "IsFixedPlace");
}

void FixableLiftable::resetLiftState() {
    SimpleLiftable::resetLiftState();

    // A "fixed place" actor is put back into a fixed state when the lift state is reset.
    ksys::act::Actor* actor = mActor;
    if (actor->getMapObject()) {
        ksys::phys::RigidBody* body = actor->getMainBody();
        if (body && *mIsFixedPlace_m)
            body->changeMotionType(ksys::phys::MotionType::Fixed);
    }

    updateScale();
}

void FixableLiftable::updateScale() {
    mFixedScale = mActor->getScale().x;
}

// NON_MATCHING: codegen only. The original reloads the actor's main body pointer after reading
// *mIsFixedPlace_m while this build keeps that pointer in a register, and the contact point loop
// and the release check are scheduled in a different order; the same values, calls and branches
// are used in both.
void FixableLiftable::calc_() {
    SimpleLiftable::calc_();

    ksys::act::Actor* actor = mActor;
    ksys::phys::RigidBody* body = actor->getMainBody();
    if (!body || !actor->getMapObject())
        return;
    if (!*mIsFixedPlace_m)
        return;
    // Only a body that is still being held in place has to be released.
    if (body->getMotionType() == ksys::phys::MotionType::Dynamic)
        return;

    // Touching a body that is still being simulated releases the actor from the fixed state.
    bool has_dynamic_contact = false;
    if (auto* info = body->getContactPointInfo(); info && info->getNumContactPoints() != 0) {
        for (auto it = info->begin(); it != info->end(); ++it) {
            ksys::phys::RigidBody* other = (*it)->body_b;
            if (other && other->getMotionType() == ksys::phys::MotionType::Dynamic)
                has_dynamic_contact = true;
        }
    }

    // Release the actor once it is being attacked, once it touches a body that can move away, or
    // once its scale has shrunk enough since the fixed state was set up.
    if (uking::act::hasSensorAttackInfo(actor) || has_dynamic_contact ||
        mFixedScale - actor->getScale().x >= *mCancelFixedScale_s) {
        body->changeMotionType(ksys::phys::MotionType::Dynamic);
    }
}

// NON_MATCHING: codegen only. The sead::Atomic pointer loads of the actor's main body are volatile
// in this build, so the release check reloads the body instead of reusing the value the original
// keeps from the start of the function (three loads instead of two), and the block holding the tail
// call to SimpleLiftable::handleMessage_ is placed after the release code instead of before it.
bool FixableLiftable::handleMessage_(const ksys::Message& message) {
    ksys::act::Actor* actor = mActor;

    // A stasis hit that leaves stasis damage queued and a move trigger force both release the
    // actor from its fixed state.
    bool has_stasis_damage = false;
    if (message.getType().value == cStasisHitMessageType) {
        if (auto* damage_mgr = uking::act::getDamageMgrDerived(actor)) {
            has_stasis_damage =
                static_cast<uking::act::DamageMgr*>(damage_mgr)->getStasisDamageRecordCount() > 0;
        }
    }

    const bool is_move_trigger = message.getType().value == cMoveTriggerMessageType;
    if (!has_stasis_damage && !is_move_trigger)
        return SimpleLiftable::handleMessage_(message);

    if (mActor->getMainBody() && mActor->getMapObject() && *mIsFixedPlace_m &&
        mActor->getMainBody()->getMotionType() != ksys::phys::MotionType::Dynamic) {
        mActor->getMainBody()->changeMotionType(ksys::phys::MotionType::Dynamic);
    }
    return true;
}

}  // namespace uking::ai
