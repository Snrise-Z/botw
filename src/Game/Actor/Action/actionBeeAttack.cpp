#include "Game/Actor/Action/actionBeeAttack.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BeeAttack::BeeAttack(const InitArg& arg) : FlyMoveBase(arg) {}

BeeAttack::~BeeAttack() = default;

bool BeeAttack::init_(sead::Heap* heap) {
    return FlyMoveBase::init_(heap);
}

// NON_MATCHING: instruction scheduling and register allocation only: the target position
// components are reloaded from the stack one at a time instead of being treated as one vector
// copy, which reorders the loads and arithmetic of the direction calculation. The direction, the
// attack position and the number of instructions are otherwise the same.
void BeeAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    FlyMoveBase::enter_(params);

    sead::Vector3f target_pos;
    FlyMoveBase::getTargetPosWithHeightOffset(&target_pos);

    sead::Vector3f dir = target_pos - getActor()->getMtx().getTranslation();
    dir.normalize();

    const f32 through_dist = *mThroughDist_s;
    mAttackPos.x = target_pos.x + dir.x * through_dist;
    mAttackPos.y = target_pos.y + dir.y * through_dist;
    mAttackPos.z = target_pos.z + dir.z * through_dist;
}

void BeeAttack::leave_() {
    FlyMoveBase::leave_();
}

void BeeAttack::loadParams_() {
    FlyMoveBase::loadParams_();
    getStaticParam(&mThroughDist_s, "ThroughDist");
}

void BeeAttack::calc_() {
    FlyMoveBase::calc_();
}

void BeeAttack::getTargetPosWithHeightOffset(sead::Vector3f* out) {
    *out = mAttackPos;
}

}  // namespace uking::action
