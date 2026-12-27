#include "Game/Actor/Action/actionSimpleKnockBackShock.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

SimpleKnockBackShock::SimpleKnockBackShock(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SimpleKnockBackShock::~SimpleKnockBackShock() = default;

bool SimpleKnockBackShock::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

static sead::Vector3f getUpDirection(ksys::act::Actor* actor) {
    sead::Vector3f gravity;
    act::getActorGravity(&gravity, actor);
    auto up = -gravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

void SimpleKnockBackShock::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    sead::Vector3f velocity = actor->getVelocity();
    auto* controller = actor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }

    auto direction = sead::Vector3f::zero;
    uking::ai::getDamageImpactDir(&direction, actor,
                                  sead::DynamicCast<act::DamageMgr>(actor->getDamageMgr()));
    velocity.setScaleAdd(*mHitImpactForce_s, direction, velocity);

    ksys::util::projectOnPlane(&velocity, velocity, getUpDirection(actor));

    auto front = velocity;
    const f32 speed = front.normalize();
    act::setCharacterControllerFrontDir(controller, front);
    act::setCharacterControllerMoveSpeedPerFrame(controller, speed);
}

void SimpleKnockBackShock::leave_() {
    ksys::act::ai::Action::leave_();
}

void SimpleKnockBackShock::loadParams_() {
    getStaticParam(&mHitImpactForce_s, "HitImpactForce");
    getStaticParam(&mVelReduce_s, "VelReduce");
    getStaticParam(&mVelReduceOnGround_s, "VelReduceOnGround");
}

// NON_MATCHING: The compiler selects the address of the ground or air damping parameter
// instead of branching to load it, and moves the missing-controller exit to the end.
void SimpleKnockBackShock::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* actor = mActor;
    auto* controller = actor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }

    const f32 reduction = act::isBgGroundHit(actor, false) ? *mVelReduceOnGround_s : *mVelReduce_s;
    act::dampCharacterControllerVelocityExceptAlongDir(controller, -sead::Vector3f::ey, reduction);
}

}  // namespace uking::action
